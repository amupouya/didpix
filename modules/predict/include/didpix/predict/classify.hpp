#pragma once

/// @file
/// @brief Batched classification and element labels in either tensor order.

#include <didpix/predict/score.hpp>
#include <cstring>
#include <stdexcept>

namespace didpix::predict {
/// Borrow a compact [rows,fields] matrix or its [fields,rows] transpose.
class Matrix {
public:
    Matrix(std::span<const float> data, size_t rows, size_t fields, bool transposed = false);

    Matrix(size_t rows, size_t fields, bool transposed, std::span<const std::byte> bytes);

    [[nodiscard]] size_t rows() const noexcept { return rows_; }

    [[nodiscard]] size_t fields() const noexcept { return fields_; }

    [[nodiscard]] size_t stride() const noexcept { return transposed_ ? rows_ : 1; }

    /// Suffix starting at one field. Read further fields with stride().
    [[nodiscard]] std::span<const std::byte> from(size_t row, size_t field = 0) const;

    [[nodiscard]] float at(size_t row, size_t field) const;

private:
    std::span<const std::byte> data_;
    size_t rows_, fields_;
    bool transposed_;
};

inline float Matrix::at(size_t row, size_t field) const {
    float x;
    std::memcpy(&x, from(row, field).data(), sizeof(float));
    return x;
}

inline std::span<const std::byte> Matrix::from(size_t row, size_t field) const {
    if (row >= rows_ || field >= fields_) {
        throw std::out_of_range("Prediction matrix index");
    }
    return data_.subspan(sizeof(float) *
                         (transposed_ ? field * rows_ + row : row * fields_ + field));
}

struct Label {
    uint64_t id;
    Score score;
};

/// IDs can name samples, points, mask cells, mesh faces or voxels.
/// Empty predictions have no entries. Labels preserve input row order.
[[nodiscard]] std::vector<Label> classify(Matrix values, std::span<const uint64_t> ids,
                                          const Classes &classes, size_t top = 1,
                                          size_t limit = 1u << 22, std::stop_token stop = {});
} // namespace didpix::predict
