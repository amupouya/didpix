#include <didpix/predict/classify.hpp>

#include <stdexcept>
#include <cstring>

namespace didpix::predict {
Matrix::Matrix(std::span<const float> data, size_t rows, size_t fields, bool transposed)
    : Matrix(rows, fields, transposed, std::as_bytes(data)) {}

Matrix::Matrix(size_t rows, size_t fields, bool transposed, std::span<const std::byte> data)
    : data_(data), rows_(rows), fields_(fields), transposed_(transposed) {
    if (!fields || data.size() % sizeof(float) || (data.size() / sizeof(float)) % fields ||
        data.size() / sizeof(float) / fields != rows) {
        throw std::invalid_argument("Invalid prediction matrix shape");
    }
}

float Matrix::at(size_t row, size_t field) const {
    float x;
    std::memcpy(&x, from(row, field).data(), sizeof(float));
    return x;
}

std::span<const std::byte> Matrix::from(size_t row, size_t field) const {
    if (row >= rows_ || field >= fields_) {
        throw std::out_of_range("Prediction matrix index");
    }
    return data_.subspan(sizeof(float) *
                         (transposed_ ? field * rows_ + row : row * fields_ + field));
}

std::vector<Label> classify(Matrix values, std::span<const uint64_t> ids, const Classes &classes,
                            size_t top, size_t limit, std::stop_token stop) {
    if (!top || values.rows() != ids.size() || values.fields() != classes.size()) {
        throw std::invalid_argument("Classification axes disagree");
    }
    std::vector<Label> out;
    std::vector<Score> row;
    for (size_t i = 0; i < ids.size(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Classification cancelled");
        }
        classes.rank_bytes(values.from(i), row, top, 1, values.stride());
        if (row.size() > limit - out.size()) {
            throw std::length_error("Label limit");
        }
        for (auto score : row) {
            out.push_back({ids[i], score});
        }
    }
    return out;
}
} // namespace didpix::predict
