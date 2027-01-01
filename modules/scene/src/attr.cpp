#include <didpix/scene/attr.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/tensor/cast.hpp>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <utility>

namespace didpix::scene {

Attributes::Attributes(Source source, std::size_t count, std::vector<Field> fields,
                       std::vector<Id> ids)
    : source_(source), count_(count), fields_(std::move(fields)), ids_(std::move(ids)) {
    if (!ids_.empty()) {
        if (ids_.size() != count_) {
            throw std::invalid_argument("Source ID count mismatch");
        }
        auto sorted = ids_;
        std::ranges::sort(sorted);
        if (std::ranges::adjacent_find(sorted) != sorted.end()) {
            throw std::invalid_argument("Duplicate source ID");
        }
    }
    std::vector<std::string_view> names;
    names.reserve(fields_.size());
    for (const auto &f : fields_) {
        const auto &shape = f.data.layout().shape();
        if (f.name.empty() || shape.empty() || shape.size() > 2 || shape[0] != count_ ||
            (shape.size() == 2 && !shape[1])) {
            throw std::invalid_argument("Invalid attribute column");
        }
        names.push_back(f.name);
    }
    std::ranges::sort(names);
    if (std::ranges::adjacent_find(names) != names.end()) {
        throw std::invalid_argument("Duplicate field name");
    }
}

Ref Attributes::ref(std::size_t row) const {
    if (row >= count_) {
        throw std::out_of_range("Unknown source row");
    }
    return {source_, ids_.empty() ? static_cast<Id>(row) : ids_[row]};
}

const tensor::View &Attributes::field(std::string_view name) const & {
    auto it = std::ranges::find(fields_, name, &Field::name);
    if (it == fields_.end()) {
        throw std::out_of_range("Unknown attribute");
    }
    return it->data;
}

void Attributes::disjoint(std::span<const std::byte> bytes) const {
    for (const auto &f : fields_) {
        buf::disjoint(f.data.footprint(), bytes);
    }
}

namespace {

template <class T, class Predicate>
void select_rows(const tensor::View &field, std::span<std::uint8_t> selected, bool first,
                 const std::stop_token &stop, Predicate matches) {
    auto slot = field.layout().origin();
    const auto stride = field.layout().strides()[0];
    const auto bytes = field.storage();
    for (std::size_t begin = 0; begin < selected.size();) {
        tensor::checkpoint(stop);
        const auto end = begin + std::min<std::size_t>(4096, selected.size() - begin);
        for (auto i = begin; i < end; ++i, slot += stride) {
            if (first || selected[i]) {
                selected[i] = matches(tensor::load<T>(bytes.data() + slot * sizeof(T)));
            }
        }
        begin = end;
    }
}

} // namespace

void Attributes::where(std::span<const Condition> conditions, std::span<std::uint8_t> selected,
                       const std::stop_token &stop) const {
    tensor::checkpoint(stop);
    if (selected.size() != count_) {
        throw std::invalid_argument("Selection size mismatch");
    }
    disjoint(std::as_bytes(selected));
    buf::disjoint(conditions, selected);
    for (const auto &test : conditions) {
        buf::disjoint(std::span(test.field), selected);
    }
    if (conditions.empty()) {
        std::ranges::fill(selected, 1);
        return;
    }
    // The first predicate initializes every byte. Subsequent predicates only
    // refine survivors, including for fields whose decoding can fail.
    bool first = true;
    for (const auto &test : conditions) {
        const auto &v = field(test.field);
        if (v.layout().rank() != 1) {
            throw std::invalid_argument("Expected scalar field");
        }
        const auto *band = std::get_if<Band>(&test.value);
        if (band && !(band->low <= band->high)) {
            throw std::invalid_argument("Invalid attribute band");
        }
        tensor::visit(v.dtype(), [&]<class T>() {
            using Value = decltype(tensor::load<T>(nullptr));
            if (!band && !std::is_integral_v<Value>) {
                throw std::invalid_argument("Expected integral ID field");
            }
            if (band) {
                select_rows<T>(v, selected, first, stop, [range = *band](Value x) {
                    return x >= range.low && x <= range.high;
                });
            } else if constexpr (std::is_integral_v<Value>) {
                select_rows<T>(v, selected, first, stop, [id = std::get<Id>(test.value)](Value x) {
                    return std::cmp_equal(x, id);
                });
            }
        });
        first = false;
    }
}

void Attributes::gather(std::string_view name, std::span<const std::size_t> rows,
                        const tensor::Writable &dest, const std::stop_token &stop) const {
    tensor::checkpoint(stop);
    const auto &v = field(name);
    const auto &layout = v.layout();
    auto shape = layout.shape();
    shape[0] = rows.size();
    if (dest.dtype() != v.dtype() || shape != dest.layout().shape()) {
        throw std::invalid_argument("Gather output mismatch");
    }
    auto output = dest.flat();
    disjoint(output);
    buf::disjoint(rows, output);
    const auto width = tensor::width(v.dtype()), cols = shape.size() == 1 ? 1 : shape[1];
    const auto dc = shape.size() == 1 ? 1 : layout.strides()[1];
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if ((i & 4095u) == 0) {
            tensor::checkpoint(stop);
        }
        if (rows[i] >= count_) {
            throw std::out_of_range("Gather index outside column");
        }
        // Tensor validation proves every slot is in bounds, including signed strides.
        const auto slot = layout.origin() + rows[i] * layout.strides()[0];
        auto *target = output.data() + i * cols * width;
        if (dc == 1) {
            std::memcpy(target, v.storage().data() + slot * width, cols * width);
        } else {
            for (std::size_t j = 0; j < cols; ++j) {
                std::memcpy(target + j * width, v.storage().data() + (slot + j * dc) * width,
                            width);
            }
        }
    }
}

} // namespace didpix::scene
