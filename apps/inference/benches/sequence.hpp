#pragma once
#include "../tests/fixture.hpp"

namespace didpix::apps::inference::fixture {
// A pinned profile and one known box per frame. Construction stays outside
// the measurement so each client can choose whether to retain a snapshot.
inline Batch sequence(size_t n) {
    auto result = test::saved();
    result.predictions.reserve(n);
    result.keys.reserve(n);
    result.keys.front().ordinal = 0;
    for (size_t i = 1; i < n; ++i) {
        result.keys.push_back({5, 3, i, 10});
        result.predictions.push_back(result.predictions.front());
        result.predictions.back().id = i + 1;
    }
    return result;
}
} // namespace didpix::apps::inference::fixture
