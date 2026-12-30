#include <didpix/data/sample.hpp>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <tuple>

namespace didpix::data {

void Limits::check(std::size_t count) const {
    if (stop.stop_requested()) {
        throw Cancelled();
    }
    if (count > rows) {
        throw std::length_error("Dataset row limit");
    }
}

void Limits::emit(std::size_t count) const {
    check();
    if (count > output) {
        throw std::length_error("Dataset output limit");
    }
}

void Limits::charge(std::size_t &used, std::size_t count, std::size_t width) const {
    if (width && count > (unlimited - used) / width) {
        throw std::overflow_error("Dataset byte count");
    }
    used += count * width;
    if (used > bytes) {
        throw std::length_error("Dataset byte limit");
    }
}

const Slot *Sample::role(Id id) const noexcept {
    for (const auto &s : slots) {
        if (s.role == id) {
            return &s;
        }
    }
    return nullptr;
}

const Document *Sample::document(Id id) const noexcept {
    for (const auto &d : documents) {
        if (d.head.id == id) {
            return &d;
        }
    }
    return nullptr;
}

void validate_offsets(std::span<const std::size_t> offsets, std::size_t count) {
    if (offsets.empty() || offsets.front() != 0 || offsets.back() != count ||
        !std::ranges::is_sorted(offsets)) {
        throw std::invalid_argument("Invalid column offsets");
    }
}

namespace {

// Sort scratch IDs so validation leaves the caller's row order untouched.
template <class T, class F>
bool repeated(std::span<const T> rows, F key, std::vector<Id> &scratch) {
    if (rows.size() < 2) {
        return false;
    }
    scratch.clear();
    for (const auto &v : rows) {
        scratch.push_back(key(v));
    }
    std::ranges::sort(scratch);
    return std::ranges::adjacent_find(scratch) != scratch.end();
}

std::optional<Fault> problem(const Sample &sample, std::vector<Id> &scratch, Limits limits) {
    if (sample.alias && (sample.alias->space.empty() || sample.alias->text.empty())) {
        return Fault::alias;
    }
    if (repeated(sample.slots, [](const Slot &s) { return s.role; }, scratch)) {
        return Fault::slot;
    }
    for (const auto &s : sample.slots) {
        if (s.modality > Modality::other || s.state > Availability::unknown ||
            (s.state == Availability::available && !s.asset && !s.source) ||
            (s.time && !s.timebase)) {
            return Fault::slot;
        }
        if (s.extent && (!s.extent->width || !s.extent->height || !s.extent->depth)) {
            return Fault::extent;
        }
        if (s.interval && s.interval->end <= s.interval->begin) {
            return Fault::interval;
        }
    }
    if (repeated(sample.documents, [](const Document &d) { return d.head.id; }, scratch)) {
        return Fault::document;
    }
    for (auto &d : sample.documents) {
        if (d.layer > ann::Layer::reference) {
            return Fault::document;
        }
    }
    auto known = [&](Id id) {
        return sample.documents.size() < 2 ? sample.document(id) != nullptr
                                           : std::ranges::binary_search(scratch, id);
    };
    for (auto &c : sample.coverage) {
        if (!known(c.document) || c.file > ann::LabelFile::present ||
            c.state > ann::Examination::negative) {
            return Fault::coverage;
        }
    }
    for (auto &l : sample.labels) {
        limits.check();
        if (!known(l.focus.document)) {
            return Fault::label;
        }
    }
    return {};
}

struct Counts {
    std::size_t slots = 0, documents = 0, labels = 0, coverage = 0, text = 0, peak = 0;
};

Counts measure(std::span<const Sample> rows, Limits limits, std::size_t &used) {
    Counts c;
    for (const auto &r : rows) {
        limits.check();
        c.peak = std::max({c.peak, r.documents.size(), r.slots.size()});
        auto add = [&](std::size_t &total, std::size_t n, std::size_t w) {
            limits.charge(used, n, w);
            total += n;
        };
        add(c.slots, r.slots.size(), sizeof(Slot));
        add(c.documents, r.documents.size(), sizeof(Document));
        add(c.labels, r.labels.size(), sizeof(Label));
        add(c.coverage, r.coverage.size(), sizeof(Coverage));
        add(c.text, r.locator.size(), 1);
        if (r.alias) {
            add(c.text, r.alias->space.size(), 1);
            add(c.text, r.alias->text.size(), 1);
        }
    }
    return c;
}

template <class T>
std::span<const T> append(std::vector<T> &dst, std::span<const T> src) {
    auto start = dst.size();
    if (!src.empty()) {
        dst.insert(dst.end(), src.begin(), src.end());
    }
    return std::span<const T>(dst).subspan(start);
}

} // namespace

void Column::validate(Version expected, Limits limits) const {
    limits.check(cells.size());
    if (snapshot != expected || !type || type >= std::variant_size_v<Value>) {
        throw std::invalid_argument("Invalid field scope or type");
    }
    const Subject *previous = nullptr;
    for (const auto &c : cells) {
        limits.check();
        if (c.subject.sample.key.dataset != snapshot.id || (previous && *previous >= c.subject) ||
            (c.value.index() && c.value.index() != type) ||
            (std::holds_alternative<double>(c.value) &&
             !std::isfinite(std::get<double>(c.value)))) {
            throw std::invalid_argument("Invalid field projection");
        }
        previous = &c.subject;
    }
}

Value Column::lookup(Subject key) const {
    auto it = std::ranges::lower_bound(cells, key, {}, &Cell::subject);
    return it != cells.end() && it->subject == key ? it->value : Value{};
}

Inspection inspect(std::span<const Sample> rows, Limits limits, bool check_keys) {
    limits.check(rows.size());
    std::size_t used = 0;
    auto c = measure(rows, limits, used);
    limits.charge(used, c.peak, sizeof(Id));
    // Equal adjacent keys already have the required input-ordinal tie order.
    const bool reorder =
        check_keys && !std::ranges::is_sorted(rows, {}, [](const Sample &r) { return r.ref.key; });
    limits.charge(used, reorder ? rows.size() : 0, sizeof(std::size_t));
    std::vector<Id> scratch;
    scratch.reserve(c.peak);
    std::vector<std::size_t> order(reorder ? rows.size() : 0);
    std::iota(order.begin(), order.end(), 0);
    std::ranges::sort(order, {}, [&](auto i) { return std::pair(rows[i].ref.key, i); });
    Inspection out;
    auto report = [&](std::size_t i, Fault fault) {
        ++out.invalid;
        if (out.issues.size() < limits.output) {
            limits.charge(used, 1, sizeof(Issue));
            out.issues.push_back({i, fault});
        }
    };
    for (std::size_t j = 0; j < rows.size(); ++j) {
        limits.check();
        auto i = reorder ? order[j] : j;
        if (check_keys && j && rows[i].ref.key == rows[reorder ? order[j - 1] : j - 1].ref.key) {
            report(i, Fault::duplicate);
        } else if (auto f = problem(rows[i], scratch, limits)) {
            report(i, *f);
        }
        ++out.examined;
    }
    if (reorder) {
        std::ranges::sort(out.issues, {}, &Issue::row);
    }
    return out;
}

struct Samples::Storage {
    std::vector<Sample> rows;
    std::vector<std::size_t> keys, aliases;
    std::vector<Slot> slots;
    std::vector<Document> docs;
    std::vector<Label> labels;
    std::vector<Coverage> coverage;
    std::vector<char> text;
    std::size_t bytes = 0;
};

Samples::Samples(std::span<const Sample> rows, Limits limits) {
    limits.check(rows.size());
    limits.emit(rows.size());
    auto b = std::make_shared<Storage>();
    limits.charge(b->bytes, rows.size(), sizeof(Sample) + 2 * sizeof(std::size_t));
    auto c = measure(rows, limits, b->bytes);
    auto peak = b->bytes;
    limits.charge(peak, c.peak, sizeof(Id));
    std::vector<Id> scratch;
    scratch.reserve(c.peak);
    b->text.reserve(c.text);
    b->rows.reserve(rows.size());
    b->keys.reserve(rows.size());
    b->aliases.reserve(rows.size());
    b->slots.reserve(c.slots);
    b->docs.reserve(c.documents);
    b->labels.reserve(c.labels);
    b->coverage.reserve(c.coverage);
    auto own = [&](std::string_view s) -> std::string_view {
        if (s.empty()) {
            return {};
        }
        auto part = append(b->text, std::span<const char>(s.data(), s.size()));
        return {part.data(), part.size()};
    };
    for (auto r : rows) {
        limits.check();
        if (problem(r, scratch, limits)) {
            throw std::invalid_argument("Malformed sample");
        }
        if (r.alias) {
            r.alias = Alias{own(r.alias->space), own(r.alias->text)};
            b->aliases.push_back(b->rows.size());
        }
        r.locator = own(r.locator);
        r.slots = append(b->slots, r.slots);
        r.documents = append(b->docs, r.documents);
        r.labels = append(b->labels, r.labels);
        r.coverage = append(b->coverage, r.coverage);
        b->keys.push_back(b->rows.size());
        b->rows.push_back(r);
    }
    auto key = [&](auto i) { return b->rows[i].ref.key; };
    if (!std::ranges::is_sorted(b->keys, {}, key)) {
        std::ranges::sort(b->keys, {}, key);
    }
    if (std::ranges::adjacent_find(b->keys, {}, key) != b->keys.end()) {
        throw std::invalid_argument("Duplicate sample key");
    }
    std::ranges::sort(b->aliases, {}, [&](auto i) {
        return std::tuple(key(i).dataset, *b->rows[i].alias, key(i).id);
    });
    limits.check();
    store_ = std::move(b);
}

std::span<const Sample> Samples::rows() const & {
    return store_->rows;
}

const Sample *Samples::find(Key k) const & {
    auto &idx = store_->keys;
    auto i = std::ranges::lower_bound(idx, k, {}, [&](auto j) { return store_->rows[j].ref.key; });
    return i != idx.end() && store_->rows[*i].ref.key == k ? &store_->rows[*i] : nullptr;
}

std::vector<Key> Samples::resolve(Id dataset, Alias alias, Limits limits) const {
    limits.check();
    auto matches =
        std::ranges::equal_range(store_->aliases, std::pair(dataset, alias), {}, [&](auto i) {
            auto &r = store_->rows[i];
            return std::pair(r.ref.key.dataset, *r.alias);
        });
    limits.emit(matches.size());
    std::size_t used = 0;
    limits.charge(used, matches.size(), sizeof(Key));
    std::vector<Key> result;
    result.reserve(matches.size());
    for (auto i : matches) {
        limits.check();
        result.push_back(store_->rows[i].ref.key);
    }
    return result;
}

std::size_t Samples::bytes() const noexcept {
    return store_->bytes;
}

} // namespace didpix::data
