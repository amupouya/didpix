#pragma once

#include <didpix/mask/runs.hpp>

namespace didpix::mask::fixture {
inline Runs stripe(Shape s, unsigned x0, unsigned x1) {
    std::vector<Run> rows;
    rows.reserve(s.height);
    for (unsigned y = 0; y < s.height; ++y) {
        rows.push_back({0, y, x0, x1});
    }
    return Runs(s, std::move(rows));
}
} // namespace didpix::mask::fixture
