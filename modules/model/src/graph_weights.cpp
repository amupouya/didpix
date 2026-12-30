#include "graph.hpp"
#include <didpix/tensor/size.hpp>
#include <algorithm>
#include <bit>
#include <cstring>
#include <utility>

namespace didpix::model::detail {
std::optional<tensor::DType> dtype(int type) {
    using D = tensor::DType;
    switch (type) {
    case Proto::FLOAT:
        return D::f32;
    case Proto::DOUBLE:
        return D::f64;
    case Proto::FLOAT16:
        return D::f16;
    case Proto::BFLOAT16:
        return D::bf16;
    case Proto::BOOL:
        return D::boolean;
    case Proto::INT8:
        return D::i8;
    case Proto::UINT8:
        return D::u8;
    case Proto::INT16:
        return D::i16;
    case Proto::UINT16:
        return D::u16;
    case Proto::INT32:
        return D::i32;
    case Proto::UINT32:
        return D::u32;
    case Proto::INT64:
        return D::i64;
    case Proto::UINT64:
        return D::u64;
    default:
        return {};
    }
}

namespace {
std::optional<size_t> storage(int type, tensor::CompactSize layout) {
    if (auto dt = dtype(type)) {
        return layout.bytes(*dt);
    }
    if (type == Proto::INT4 || type == Proto::UINT4 || type == Proto::FLOAT4E2M1) {
        return layout.elements / 2 + layout.elements % 2;
    }
    if ((type >= 17 && type <= 20) || type == Proto::FLOAT8E8M0) {
        return layout.elements;
    }
    return {};
}

// ONNX raw_data is little endian and has no alignment guarantee.
template <class T>
void decode(std::vector<double> &out, const std::string &data) {
    for (size_t i = 0; i < data.size(); i += sizeof(T)) {
        T value;
        std::memcpy(&value, data.data() + i, sizeof(T));
        if constexpr (std::endian::native == std::endian::big) {
            auto *first = reinterpret_cast<unsigned char *>(&value);
            std::reverse(first, first + sizeof(T));
        }
        out.push_back(value);
    }
}

void coefficients(Weight &w, const Proto &data) {
    if (data.has_raw_data()) {
        switch (w.native_type) {
        case Proto::FLOAT:
            decode<float>(w.values, data.raw_data());
            break;
        case Proto::INT8:
            decode<int8_t>(w.values, data.raw_data());
            break;
        case Proto::UINT8:
            decode<uint8_t>(w.values, data.raw_data());
            break;
        case Proto::INT32:
            decode<int32_t>(w.values, data.raw_data());
            break;
        }
    } else if (w.native_type == Proto::FLOAT) {
        w.values.assign(data.float_data().begin(), data.float_data().end());
    } else if (w.native_type == Proto::INT8 || w.native_type == Proto::UINT8 ||
               w.native_type == Proto::INT32) {
        w.values.assign(data.int32_data().begin(), data.int32_data().end());
    }
}
} // namespace

Weight weight(const Proto &data, std::vector<External> &manifest, size_t &budget) {
    Weight w{data.name(), data.data_type(), {}, {}};
    if (data.dims_size() > int(tensor::max_rank) || data.has_segment()) {
        throw std::invalid_argument("Unsupported initializer layout");
    }
    for (auto n : data.dims()) {
        if (!std::in_range<size_t>(n)) {
            throw std::invalid_argument("Invalid weight extent");
        }
        w.shape.push_back(n);
    }
    const auto layout = tensor::compact_size(w.shape);
    w.elements = layout.elements;
    w.bytes = storage(w.native_type, layout);
    const size_t typed = size_t(data.float_data_size()) + data.double_data_size() +
                         data.int32_data_size() + data.int64_data_size() + data.uint64_data_size() +
                         data.string_data_size();
    if (typed && (data.has_raw_data() || data.data_location() == Proto::EXTERNAL)) {
        throw std::invalid_argument("Multiple weight encodings");
    }
    if (data.data_location() == Proto::EXTERNAL) {
        if (!w.bytes || data.has_raw_data()) {
            throw std::invalid_argument("Ambiguous external storage");
        }
        Properties fields;
        for (const auto &pair : data.external_data()) {
            if (!fields.emplace(pair.key(), pair.value()).second) {
                throw std::invalid_argument("Duplicate external field");
            }
        }
        manifest.push_back(external(w.name, fields, *w.bytes));
    } else {
        if (data.external_data_size() ||
            (data.has_raw_data() && w.bytes && *w.bytes != data.raw_data().size())) {
            throw std::invalid_argument("Invalid weight storage");
        }
        if (!data.has_raw_data() && dtype(data.data_type()) && typed != layout.elements) {
            throw std::invalid_argument("Incomplete typed initializer");
        }
        if (budget && w.bytes && layout.elements <= budget) {
            coefficients(w, data);
            if (!w.values.empty() && w.values.size() != layout.elements) {
                throw std::invalid_argument("Incomplete weight vector");
            }
            budget -= w.values.size();
        }
    }
    return w;
}
} // namespace didpix::model::detail
