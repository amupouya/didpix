#include <didpix/io/reader.hpp>
#include <gtest/gtest.h>
#include <array>
#include <fstream>
#include <stdexcept>

namespace didpix::io {

TEST(Reader, NestedWindowsAndIndependentCopies) {
    std::array<std::byte, 64> data{};
    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = std::byte(i);
    }
    Reader outer(data);
    outer.seek(33);
    auto child = outer.window({8, 32}).window({4, 6});
    ASSERT_TRUE(child.borrowed());
    EXPECT_EQ(child.borrowed()->data(), data.data() + 12);
    child.seek(-3, Origin::end);
    auto copy = child;
    auto bytes = copy.take(3, 3);
    EXPECT_EQ(bytes, (std::vector<std::byte>{std::byte{15}, std::byte{16}, std::byte{17}}));
    EXPECT_EQ(outer.tell(), 33u);
    EXPECT_EQ(child.tell(), 3u);
    EXPECT_EQ(copy.remaining(), 0u);
    EXPECT_EQ(child.window({6, 0}).size(), 0u);
    EXPECT_THROW((void)child.window({5, 2}), std::out_of_range);
}

TEST(Reader, FailedOperationsLeavePositionAndKnownShortOutputIntact) {
    std::array<std::byte, 4> data{std::byte{33}, std::byte{44}};
    Reader input(data);
    input.seek(1, Origin::begin);
    std::array<std::byte, 4> out{std::byte{88}};
    EXPECT_THROW(input.exact(out), std::out_of_range);
    EXPECT_EQ(out[0], std::byte{88});
    EXPECT_THROW(input.read(data), std::invalid_argument);
    EXPECT_THROW(input.seek(-2, Origin::current), std::out_of_range);
    EXPECT_THROW((void)input.take(3, 2), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)input.take(1, 1, stop.get_token()), std::system_error);
    EXPECT_EQ(input.tell(), 1u);
    EXPECT_EQ(input.read(out), 3u);
    EXPECT_EQ(out[0], std::byte{44});
    EXPECT_EQ(input.read(out), 0u);
    EXPECT_TRUE(input.take(0, 0).empty());
}

TEST(Reader, RetainedFileAndByteParity) {
    std::ifstream ref(__FILE__, std::ios::binary);
    std::array<char, 80> bytes{};
    ASSERT_TRUE(ref.read(bytes.data(), bytes.size()));
    Reader file{File(__FILE__)};
    auto part = file.window({7, 64});
    Reader memory(std::as_bytes(std::span(bytes)));
    memory.seek(7);
    EXPECT_FALSE(part.borrowed());
    EXPECT_EQ(part.take(64, 64), memory.take(64, 64));
    EXPECT_EQ(part.remaining(), 0u);
    EXPECT_EQ(file.tell(), 0u);
}

TEST(Reader, EmptyMemory) {
    Reader reader(std::span<const std::byte>{});
    reader.seek(0, Origin::end);
    reader.exact({});
    EXPECT_TRUE(reader.borrowed()->empty());
    EXPECT_THROW(reader.seek(1), std::out_of_range);
}

} // namespace didpix::io
