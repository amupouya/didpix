#include <didpix/ann/attr.hpp>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace didpix::ann {

namespace {

void checkpoint(const std::stop_token &stop) {
    if (stop.stop_requested()) {
        throw std::runtime_error("Attribute validation cancelled");
    }
}

void consume(std::size_t &remaining, std::size_t amount) {
    if (amount > remaining) {
        throw std::length_error("Attribute input budget exceeded");
    }
    remaining -= amount;
}

std::optional<AttrError> check_type(FieldType type, const Value &value) {
    switch (type) {
    case FieldType::boolean:
        if (std::holds_alternative<bool>(value)) {
            return {};
        }
        break;
    case FieldType::i64:
        if (std::holds_alternative<std::int64_t>(value)) {
            return {};
        }
        break;
    case FieldType::u64:
        if (std::holds_alternative<std::uint64_t>(value)) {
            return {};
        }
        break;
    case FieldType::real:
        if (const auto *number = std::get_if<double>(&value)) {
            if (!std::isfinite(*number)) {
                return AttrError::nonfinite;
            }
            return {};
        }
        break;
    case FieldType::text:
    case FieldType::choice:
        if (std::holds_alternative<std::string>(value)) {
            return {};
        }
        break;
    }
    return AttrError::type;
}

std::optional<AttrError> check_value(const Field &field, const Value &value) {
    if (auto error = check_type(field.type, value)) {
        return error;
    }
    if ((field.low && value < *field.low) || (field.high && value > *field.high)) {
        return AttrError::range;
    }
    return {};
}

void prepare(Field &field) {
    if (field.name.empty() || field.type > FieldType::choice || field.min_count > field.max_count) {
        throw std::invalid_argument("Invalid field definition");
    }
    if (field.low || field.high) {
        if (field.type != FieldType::i64 && field.type != FieldType::u64 &&
            field.type != FieldType::real) {
            throw std::invalid_argument("Only numeric fields support bounds");
        }
        if ((field.low && check_type(field.type, *field.low)) ||
            (field.high && check_type(field.type, *field.high)) ||
            (field.low && field.high && *field.high < *field.low)) {
            throw std::invalid_argument("Invalid field bounds");
        }
    }
    const bool choice = field.type == FieldType::choice;
    auto &allowed = field.allowed;
    if (choice && (allowed.empty() || allowed.size() < field.min_count)) {
        throw std::invalid_argument("Insufficient choices");
    }
    // Reject nonfinite values before sorting to preserve a strict ordering.
    for (const auto &value : allowed) {
        if (check_value(field, value) || (choice && std::get<std::string>(value).empty())) {
            throw std::invalid_argument("Invalid allowed value");
        }
    }
    std::ranges::sort(allowed);
    if (std::ranges::adjacent_find(allowed) != allowed.end()) {
        throw std::invalid_argument("Duplicate allowed value");
    }
}

// Charge every supplied item, including unknown keys and malformed lists.
// Keep only vocabulary indices for multi-select duplicate detection.
std::optional<AttrError> inspect(const Field *field, std::span<const Value> values,
                                 AttrBudget &budget, std::vector<std::size_t> &selected,
                                 const std::stop_token &stop) {
    consume(budget.values, values.size());
    std::optional<AttrError> error;
    if (!field) {
        error = AttrError::unknown;
    } else if (values.size() < field->min_count || values.size() > field->max_count) {
        error = AttrError::count;
    }
    selected.clear();
    for (const auto &value : values) {
        checkpoint(stop);
        if (const auto *text = std::get_if<std::string>(&value)) {
            consume(budget.text_bytes, text->size());
        }
        if (error) {
            continue;
        }
        error = check_value(*field, value);
        if (error || field->allowed.empty()) {
            continue;
        }
        auto it = std::ranges::lower_bound(field->allowed, value);
        if (it == field->allowed.end() || *it != value) {
            error = AttrError::disallowed;
        } else if (field->type == FieldType::choice && values.size() > 1) {
            selected.push_back(static_cast<std::size_t>(it - field->allowed.begin()));
        }
    }
    if (!error && selected.size() > 1) {
        std::ranges::sort(selected);
        if (std::ranges::adjacent_find(selected) != selected.end()) {
            return AttrError::repeated_choice;
        }
    }
    return error;
}

} // namespace

Attributes::Attributes(std::vector<Field> fields) : fields_(std::move(fields)) {
    std::ranges::sort(fields_, {}, &Field::id);
    if (std::ranges::adjacent_find(fields_, {}, &Field::id) != fields_.end()) {
        throw std::invalid_argument("Duplicate field ID");
    }
    std::vector<std::string_view> names;
    names.reserve(fields_.size());
    for (auto &field : fields_) {
        prepare(field);
        names.push_back(field.name);
        if (field.required) {
            required_.push_back(field.id);
        }
    }
    std::ranges::sort(names);
    if (std::ranges::adjacent_find(names) != names.end()) {
        throw std::invalid_argument("Duplicate field name");
    }
}

const Field *Attributes::find(FieldId id) const & noexcept {
    auto it = std::ranges::lower_bound(fields_, id, {}, &Field::id);
    return it != fields_.end() && it->id == id ? &*it : nullptr;
}

AttrReport Attributes::validate(std::span<const AttrRow> rows, AttrBudget budget,
                                const std::stop_token &stop) const {
    checkpoint(stop);
    consume(budget.rows, rows.size());
    AttrReport report;
    std::vector<Assignment> scratch;
    std::vector<std::size_t> selected;
    for (std::size_t row = 0; row < rows.size(); ++row) {
        checkpoint(stop);
        AttrRow input = rows[row];
        consume(budget.assignments, input.size());
        // Already ordered rows need no copy. Otherwise sort only the
        // descriptors and keep all strings and value lists in place.
        if (!std::ranges::is_sorted(input, {}, &Assignment::field)) {
            scratch.assign(input.begin(), input.end());
            std::ranges::sort(scratch, {}, &Assignment::field);
            input = scratch;
        }

        // Merge with required IDs only. Absent optional fields cost no scan.
        auto required = required_.begin();
        auto it = input.begin();
        while (required != required_.end() || it != input.end()) {
            checkpoint(stop);
            FieldId id;
            std::optional<AttrError> error;
            if (it == input.end() || (required != required_.end() && *required < it->field)) {
                id = *required++;
                error = AttrError::missing;
            } else {
                id = it->field;
                if (required != required_.end() && *required == id) {
                    ++required;
                }
                const bool repeated = it + 1 != input.end() && (it + 1)->field == id;
                if (repeated) {
                    do {
                        checkpoint(stop);
                        inspect(nullptr, it->values, budget, selected, stop);
                        ++it;
                    } while (it != input.end() && it->field == id);
                    error = AttrError::duplicate;
                } else {
                    error = inspect(find(id), it->values, budget, selected, stop);
                    ++it;
                }
            }
            if (error) {
                if (report.issues.size() == budget.issues) {
                    report.complete = false;
                    return report;
                }
                report.issues.push_back({row, id, *error});
            }
        }
    }
    return report;
}

} // namespace didpix::ann
