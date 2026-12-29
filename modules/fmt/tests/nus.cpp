#include <didpix/fmt/nus.hpp>
#include <gtest/gtest.h>
#include <algorithm>

namespace didpix::fmt::nus {

namespace {

using K = Kind;

Table table(Kind k, std::string_view text) {
    return {k, {1 + uint64_t(k), 7}, io::Reader(std::as_bytes(std::span(text)))};
}

constexpr auto events =
    R"([)"
    "\n"
    R"({"token":"L","sample_token":"F","calibrated_sensor_token":"CL",)"
    R"("ego_pose_token":"E","filename":"samples/l.bin","fileformat":"pcd",)"
    R"("width":0,"height":0,"timestamp":110,"is_key_frame":true,"prev":"S",)"
    R"("next":""},)"
    "\n"
    R"({"token":"C","sample_token":"F","calibrated_sensor_token":"CC",)"
    R"("ego_pose_token":"E2","filename":"img.jpg","fileformat":"jpg","width":800,)"
    R"("height":600,"timestamp":105,"is_key_frame":true,"prev":"","next":""},)"
    "\n"
    R"({"token":"S","sample_token":"F","calibrated_sensor_token":"CL",)"
    R"("ego_pose_token":"E0","filename":"sweep.bin","fileformat":"pcd","width":0,)"
    R"("height":0,"timestamp":80,"is_key_frame":false,"prev":"","next":"L"}])";

std::vector<Table> tables() {
    return {
        table(K::panoptic, R"([{"token":"P","sample_data_token":"L","filename":"panoptic.npz"}])"),
        table(K::lidarseg, R"([{"token":"P","sample_data_token":"L","filename":"labels.bin"}])"),
        table(K::sample_data, events),
        table(K::category,
              R"([{"token":"a","name":"car","index":3},{"token":"b","name":"car","index":5}])"),
        table(K::sample,
              R"([{"token":"F","scene_token":"scene","timestamp":100,"prev":"","next":""}])"),
        table(K::scene,
              R"([{"token":"scene","name":"one","log_token":"log","first_sample_token":"F",)"
              R"("last_sample_token":"F","nbr_samples":1}])"),
        table(K::sensor, R"([{"token":"cam","channel":"CAM_FRONT","modality":"camera"},)"
                         R"({"token":"lidar","channel":"LIDAR_TOP","modality":"lidar"}])"),
        table(K::calibrated_sensor,
              R"([)"
              "\n"
              R"({"token":"CL","sensor_token":"lidar","rotation":[1,0,0,0],)"
              R"("translation":[1,0,0],"camera_intrinsic":[]},)"
              "\n"
              R"({"token":"CC","sensor_token":"cam","rotation":[1,0,0,0],)"
              R"("translation":[0,1,0],"camera_intrinsic":[[100,0,10],[0,100,20],[0,0,1]]}])"),
        table(K::log, R"([{"token":"log","location":"Boston","private_number":9007199254740993}])"),
        table(K::ego_pose,
              R"([)"
              "\n"
              R"({"token":"E","timestamp":111,)"
              R"("rotation":[0.7071067811865476,0,0,0.7071067811865476],)"
              R"("translation":[10,2,0]},)"
              "\n"
              R"({"token":"E0","timestamp":80,"rotation":[1,0,0,0],"translation":[3,0,0]},)"
              "\n"
              R"({"token":"E2","timestamp":105,"rotation":[1,0,0,0],)"
              R"("translation":[12,0,0]}])")};
}

const Extensions ext{true, true};
const ExportKey key{profile(ext).key, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, "nuScenes subset"};

} // namespace

TEST(NuScenes, IndependentTicksAndTransformChain) {
    auto input = tables();
    std::ranges::reverse(input);
    Dataset d({1, 2}, input, ext);
    Frames frames{{9}, {3}, {7}};
    auto lidar = d.observe(d.find(K::sample_data, "L").value(), frames);
    EXPECT_EQ(lidar.sample_tick, 100);
    EXPECT_EQ(lidar.sensor_tick, 110);
    EXPECT_EQ(lidar.pose_tick, 111);
    auto point = lidar.world.apply({2, 0, 0});
    EXPECT_NEAR(point.x, 10, 1e-14);
    EXPECT_NEAR(point.y, 5, 1e-14);
    auto camera = d.observe(d.find(K::sample_data, "C").value(), frames);
    EXPECT_EQ(camera.sensor_tick, 105);
    EXPECT_EQ(camera.world.apply({0, 0, 0}), (geo::Point3{12, 1, 0}));
    auto sweep = d.observe(d.find(K::sample_data, "S").value(), frames);
    EXPECT_FALSE(sweep.keyframe);
    EXPECT_EQ(sweep.sensor_tick, 80);
    EXPECT_EQ(sweep.world.apply({0, 0, 0}), (geo::Point3{4, 0, 0}));
    EXPECT_NE(camera.sensor, lidar.sensor);
}

TEST(NuScenes, PointOrderAndScopedExtensionTokens) {
    Dataset d({1, 2}, tables(), ext);
    auto pan = d.find(K::panoptic, "P").value(), sem = d.find(K::lidarseg, "P").value();
    EXPECT_NE(pan, sem);
    std::array<uint64_t, 3> ids{97, 2, 500};
    auto labels = d.points(pan, std::array{3001u, 5000u, 3007u}, ids);
    EXPECT_EQ(labels[0].original, 97u);
    EXPECT_EQ(labels[1].category, d.find(K::category, "b"));
    EXPECT_EQ(labels[2].instance, 7u);
    auto classes = d.points(sem, std::array{3u, 3u, 5u}, ids);
    EXPECT_EQ(classes[2].original, 500u);
    EXPECT_FALSE(classes[2].instance);
    EXPECT_THROW((void)d.points(pan, std::array{3000u, 2000u, 3000u}, ids), Invalid);
    EXPECT_THROW((void)d.points(sem, std::array{3u, 5u}, ids), Invalid);
    ids[1] = 97;
    EXPECT_THROW((void)d.points(sem, std::array{3u, 3u, 5u}, ids), Invalid);
    EXPECT_THROW((void)Dataset({1, 2}, tables()), Invalid);
}

TEST(NuScenes, SelectionRequiresExplicitClosure) {
    Dataset d({1, 2}, tables(), ext);
    std::array selected{d.find(K::lidarseg, "P").value()};
    auto closed = d.close(selected);
    EXPECT_FALSE(closed.added.empty());
    EXPECT_TRUE(std::ranges::binary_search(closed.rows, d.find(K::sample_data, "S").value()));
    EXPECT_FALSE(std::ranges::binary_search(closed.rows, d.find(K::sample_data, "C").value()));
    EXPECT_THROW((void)check(d, selected, key), Invalid);
    auto out = check(d, closed.rows, key, {}, {}, {.chunk = 5});
    auto write = [&](K k) {
        std::string text;
        auto n = out.write(key, k, [&](auto v) {
            EXPECT_LE(v.size(), 5u);
            text.append(reinterpret_cast<const char *>(v.data()), v.size());
        });
        EXPECT_EQ(n, text.size());
        return text;
    };
    EXPECT_EQ(write(K::panoptic), "[]");
    EXPECT_NE(write(K::log).find("9007199254740993"), std::string::npos);
    auto bytes = write(K::sample_data);
    auto rows = read(table(K::sample_data, bytes));
    ASSERT_EQ(rows.size(), 2u);
    EXPECT_EQ(rows[0].token, "L");
    EXPECT_EQ(rows[1].token, "S");
    uint64_t accepted = 9;
    auto stale = key;
    ++stale.source.revision;
    EXPECT_THROW((void)out.write(stale, K::log, [](auto) { FAIL(); }, &accepted), std::exception);
    EXPECT_EQ(accepted, 0u);
    EXPECT_THROW((void)out.write(
                     key, K::log,
                     [&](auto) {
                         if (accepted) {
                             throw std::runtime_error("full");
                         }
                     },
                     &accepted),
                 std::runtime_error);
    EXPECT_EQ(accepted, 5u);
}

TEST(NuScenes, ForeignKeysAndBrokenSweep) {
    auto input = tables();
    std::string broken = events;
    broken.erase(broken.find(R"("prev":"S")") + 8, 1);
    input[2] = table(K::sample_data, broken);
    EXPECT_THROW((void)Dataset({1, 2}, input, ext), Invalid);
    input = tables();
    input.pop_back();
    EXPECT_THROW((void)Dataset({1, 2}, input, ext), Invalid);
    EXPECT_THROW((void)Dataset({1, 2}, tables(), ext, {.links = 3}), std::length_error);
    EXPECT_THROW((void)Dataset({1, 2}, tables(), ext, {.rows = 7}), std::length_error);
}

} // namespace didpix::fmt::nus
