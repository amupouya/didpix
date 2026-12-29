#include <didpix/apps/converter/stage.hpp>
#include <gtest/gtest.h>
#include "fixture.hpp"

namespace didpix::apps::converter {

TEST(ConverterStage, OnlyTheApprovedProxyReachesTemporaryStorage) {
    auto preview = test::prepare();
    size_t calls = 0;
    auto store = [&](const Sidecar &sidecar, std::span<const std::byte> bytes) {
        ++calls;
        EXPECT_EQ(sidecar.rows[0].object.id, 85u);
        EXPECT_EQ(sidecar.request.image.sample.key.id, 113u);
        EXPECT_EQ(std::string_view(reinterpret_cast<const char *>(bytes.data()), bytes.size()),
                  "1 0.5 0.5 0.5 0.5\n");
    };
    auto request = test::request();
    EXPECT_THROW((void)stage(Plan(preview), request, store), std::logic_error);
    auto losses = preview.findings();
    Plan approved(preview, Approval{request, {losses[0], losses[1]}});
    auto stale = request;
    ++stale.key.resources.revision;
    EXPECT_THROW((void)stage(approved, stale, store), std::invalid_argument);
    EXPECT_THROW((void)stage(approved, request, store, {.bytes = 5}), std::length_error);
    EXPECT_EQ(calls, 0u);
    EXPECT_EQ(stage(approved, request, store), 18u);
    EXPECT_EQ(calls, 1u);
}

TEST(ConverterStage, EmptyLabelsStillCarryImageIdentity) {
    Plan empty(test::prepare(15));
    size_t calls = 0;
    EXPECT_EQ(stage(empty, test::request(15),
                    [&](const Sidecar &info, auto bytes) {
                        ++calls;
                        EXPECT_EQ(info.file, "empty.png");
                        EXPECT_TRUE(bytes.empty());
                        EXPECT_TRUE(info.rows.empty());
                    }),
              0u);
    EXPECT_EQ(calls, 1u);
}

TEST(ConverterStage, CancellationAndFailedStorageAreNotSuccess) {
    Plan plan(test::prepare(14));
    std::stop_source stop;
    stop.request_stop();
    auto fail = [](auto &, auto) { throw std::runtime_error("disk full"); };
    EXPECT_THROW((void)stage(plan, test::request(14), fail, {.stop = stop.get_token()}),
                 data::Cancelled);
    EXPECT_THROW((void)stage(plan, test::request(14), fail), std::runtime_error);
}
} // namespace didpix::apps::converter
