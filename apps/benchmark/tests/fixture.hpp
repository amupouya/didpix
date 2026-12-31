#pragma once
#include <didpix/apps/benchmark/spec.hpp>

namespace didpix::apps::benchmark::test {
inline Spec spec() {
    Spec s;
    s.model = "digest";
    s.build = "release";
    s.hardware = "host-1";
    s.runtime = "runtime-1";
    s.device = "cpu";
    s.precision = "f32";
    return s;
}
} // namespace didpix::apps::benchmark::test
