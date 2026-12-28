#include <didpix/io/stream.hpp>
#include <gtest/gtest.h>
#include <array>
#include <fstream>
#include <sstream>

namespace didpix::io {

TEST(Stream, BorrowedChunksAndExactTail) {
    std::array<std::byte, 14> data{};
    std::array<std::byte, 4> scratch{};
    Reader in(data);
    in.seek(2);
    std::vector<std::size_t> lengths;
    transfer(in, 11, scratch, [&](auto chunk) {
        EXPECT_EQ(chunk.data(), data.data() + in.tell());
        lengths.push_back(chunk.size());
    });
    EXPECT_EQ(lengths, (std::vector<std::size_t>{4, 4, 3}));
    EXPECT_EQ(in.tell(), 13u);
    EXPECT_THROW(transfer(in, 2, scratch, [](auto) {}), std::out_of_range);
    EXPECT_THROW(transfer(in, 1, {}, [](auto) {}), std::length_error);
    EXPECT_THROW(transfer(in, 1, scratch, {}), std::invalid_argument);
    transfer(in, 0, {}, [](auto) { FAIL(); });
}

TEST(Stream, FileScratchAndFailedSinkResume) {
    Reader in{File(__FILE__)};
    std::array<std::byte, 17> scratch{};
    std::size_t calls = 0;
    auto fail = [&](auto chunk) {
        EXPECT_EQ(chunk.data(), scratch.data());
        if (++calls == 2) {
            throw std::runtime_error("rejected");
        }
    };
    EXPECT_THROW(transfer(in, 50, scratch, fail), std::runtime_error);
    EXPECT_EQ(in.tell(), 17u);
    std::ostringstream out;
    transfer(in, 33, scratch, [&](auto chunk) { write(out, chunk); });
    std::string expected(33, ' ');
    std::ifstream ref(__FILE__, std::ios::binary);
    ref.seekg(17);
    ASSERT_TRUE(ref.read(expected.data(), 33));
    EXPECT_EQ(out.str(), expected);
    EXPECT_EQ(in.tell(), 50u);
}

TEST(Stream, CancellationBetweenChunks) {
    std::array<std::byte, 64> data{};
    Reader in(data);
    std::array<std::byte, 7> scratch{};
    std::stop_source stop;
    auto sink = [&](auto) { stop.request_stop(); };
    try {
        transfer(in, 64, scratch, sink, stop.get_token());
        FAIL();
    } catch (const std::system_error &e) {
        EXPECT_EQ(e.code(), std::errc::operation_canceled);
    }
    EXPECT_EQ(in.tell(), 7u);
}

TEST(Stream, SequentialBinaryAndPrematureEnd) {
    std::istringstream input(std::string("ab\0cd", 5));
    std::array<std::byte, 3> scratch{};
    std::ostringstream output;
    auto accept = [&](auto bytes) { write(output, bytes); };
    EXPECT_THROW(transfer(input, 6, scratch, accept), std::ios_base::failure);
    EXPECT_EQ(output.str(), std::string("ab\0", 3));
    output.setstate(std::ios_base::badbit);
    EXPECT_THROW(write(output, scratch), std::ios_base::failure);
}

TEST(Stream, BoundedMultiMegabyteBatch) {
    constexpr std::size_t n = 3 * 1024 * 1024 + 5;
    std::vector<std::byte> source(n);
    for (std::size_t i = 0; i < n; ++i) {
        source[i] = std::byte(i % 251);
    }
    Reader input(source);
    std::array<std::byte, 16384> scratch{};
    std::size_t chunks = 0, total = 0;
    transfer(input, n, scratch, [&](auto chunk) {
        EXPECT_LE(chunk.size(), scratch.size());
        EXPECT_EQ(chunk.front(), std::byte(total % 251));
        total += chunk.size();
        ++chunks;
        EXPECT_EQ(chunk.back(), std::byte((total - 1) % 251));
    });
    EXPECT_EQ(total, n);
    EXPECT_EQ(chunks, 193u);
}

} // namespace didpix::io
