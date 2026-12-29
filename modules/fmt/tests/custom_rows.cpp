#include <didpix/fmt/custom.hpp>
#include <gtest/gtest.h>

namespace didpix::fmt::custom {

namespace {

std::vector<Row> load(Text text, const Mapping &mapping) {
    return read(io::Reader(std::as_bytes(std::span(text))), mapping);
}

} // namespace

TEST(CustomRows, GroupAndJoinByTypedNamespace) {
    Mapping samples({"inventory",
                     {1, 1},
                     Format::csv,
                     {{"id", "id", Type::text, Role::sample, true, {}, "camera"}}});
    Mapping frames({"tracks",
                    {2, 1},
                    Format::csv,
                    {{"asset", "id", Type::text, Role::sample, true, {}, "camera"},
                     {"track", "trk", Type::id, Role::track, true, {}, "clip"},
                     {"frame", "tick", Type::integer, Role::frame, true, "ticks"}},
                    {"asset", "track"}});
    auto right = load("id\n01\n1", samples);
    auto left = load("id,trk,tick\n1,7,3\n01,7,4\n1,7,5\nmissing,1,6", frames);
    EXPECT_EQ(groups(left, frames), (std::vector<std::vector<size_t>>{{0, 2}, {1}, {3}}));
    EXPECT_EQ(join(left, frames, "asset", right, samples, "id"),
              (std::vector<std::optional<size_t>>{1, 0, 1, {}}));
    right.push_back(right.front());
    EXPECT_THROW((void)join(left, frames, "asset", right, samples, "id"), Invalid);
    EXPECT_THROW((void)join(left, frames, "track", right, samples, "id"), Invalid);
}

TEST(CustomRows, DeclaredSpatialReference) {
    Mapping m({"spatial",
               {1, 2},
               Format::json,
               {{"frame", "/frame", Type::text, Role::space, true, {}, "calibration"},
                {"positions", "/points", Type::numbers, Role::geometry, true, "m", "calibration",
                 Order::xyz}}});
    auto rows = load(R"([{"frame":"lidar","points":[0,1,2,3,4,5]}])", m);
    EXPECT_EQ(std::get<Numbers>(rows[0].cells[1]).size(), 6u);
    EXPECT_THROW((void)box(rows[0], m, "positions"), Invalid);
    EXPECT_THROW((void)load(R"([{"frame":"lidar","points":[1,2]}])", m), Invalid);
}

} // namespace didpix::fmt::custom
