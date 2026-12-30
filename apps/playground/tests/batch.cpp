#include <didpix/apps/playground/batch.hpp>
#include <gtest/gtest.h>

namespace didpix::apps::playground {

TEST(Batch, MixedInputsRetainOrderAndFailureEvidence) {
    std::uint8_t raw[]{1, 2, 3, 4};
    img::View v({std::as_bytes(std::span(raw)), img::DType::u8, tensor::Layout({2, 2})},
                img::Format::gray);
    Original rows[]{{{{4, 10}, 3}, v}, {{{4, 11}, 2}, v.roi(0, 0, 1, 1)}, {{{4, 12}, 1}, v}};
    Recipe r({}, {{1, Warp{pipe::Crop{1, 0}, 1, 2}}});
    size_t next = 0;
    auto stats =
        batch(r, rows,
              [&](const Item &item) {
                  EXPECT_EQ(item.index, next++);
                  EXPECT_EQ(item.source, rows[item.index].ref);
                  if (item.index == 1) {
                      EXPECT_FALSE(item.result);
                      ASSERT_TRUE(item.error);
                      EXPECT_THROW(std::rethrow_exception(item.error), std::invalid_argument);
                  } else {
                      ASSERT_TRUE(item.result);
                      EXPECT_FALSE(item.error);
                      EXPECT_EQ(item.result->image().row(1)[0], std::byte{4});
                  }
              },
              {.rows = 3, .bytes = 2});
    EXPECT_EQ(next, 3u);
    EXPECT_EQ(stats.completed, 2u);
    EXPECT_EQ(stats.failed, 1u);
}

TEST(Batch, RespectLimitsStopAndCallbackFailures) {
    std::array<std::byte, 1> b{};
    Original o{{}, img::View({b, img::DType::u8, tensor::Layout({1, 1})}, img::Format::gray)};
    Original rows[]{o, o};
    Recipe r({});
    std::stop_source stop;
    size_t count = 0;
    auto sink = [&](const Item &) {
        ++count;
        stop.request_stop();
    };
    EXPECT_THROW((void)batch(r, rows, sink, {.rows = 1}), std::length_error);
    EXPECT_EQ(count, 0u);
    EXPECT_THROW((void)batch(r, rows, sink, {.stop = stop.get_token()}), data::Cancelled);
    EXPECT_EQ(count, 1u);
    EXPECT_THROW(
        (void)batch(r, rows, [](const Item &) { throw std::runtime_error("Host failed"); }),
        std::runtime_error);
    EXPECT_EQ(batch(r, {}, sink).completed, 0u);
}

} // namespace didpix::apps::playground
