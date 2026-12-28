#include <didpix/io/file.hpp>
#include <gtest/gtest.h>
#include <array>
#include <fstream>
#include <future>
#include <random>
#include <utility>

namespace didpix::io {

namespace fs = std::filesystem;

struct FileTest : testing::Test {
    fs::path dir, path;

    void SetUp() override {
        auto candidate =
            fs::temp_directory_path() / ("didpix-read-" + std::to_string(std::random_device{}()));
        ASSERT_TRUE(fs::create_directory(candidate));
        dir = std::move(candidate);
        path = dir / u8"sample-λ.bin";
        std::ofstream f(path, std::ios::binary);
        f.write("0123456789", 10);
        ASSERT_TRUE(f.good());
    }

    void TearDown() override {
        std::error_code ec;
        fs::remove(path, ec);
        fs::remove(dir, ec);
    }
};

TEST_F(FileTest, ExtentAndShortSuffix) {
    File input(path);
    std::array<std::byte, 4> out{};
    EXPECT_EQ(input.size(), 10u);
    EXPECT_EQ(input.read_at(8, out), 2u);
    EXPECT_EQ(out[0], std::byte{'8'});
    EXPECT_EQ(out[1], std::byte{'9'});
    EXPECT_EQ(out[2], std::byte{0});
    EXPECT_EQ(input.read_at(10, out), 0u);
    EXPECT_THROW(input.read_at(11, out), std::out_of_range);
    std::ofstream(path, std::ios::app | std::ios::binary).put('x');
    EXPECT_EQ(input.read_at(10, out), 0u);
    EXPECT_EQ(File(path).size(), 11u);
}

TEST_F(FileTest, ConcurrentOffsetsAndSharedLifetime) {
    File input(path);
    auto read = [input](std::uint64_t offset) {
        std::array<std::byte, 2> pair{};
        for (int i = 0; i < 100; ++i) {
            if (input.read_at(offset, pair) != 2 || pair[0] != std::byte('0' + offset) ||
                pair[1] != std::byte('1' + offset)) {
                return false;
            }
        }
        return true;
    };
    auto first = std::async(std::launch::async, read, 1);
    auto last = std::async(std::launch::async, read, 8);
    EXPECT_TRUE(first.get());
    EXPECT_TRUE(last.get());
}

TEST_F(FileTest, LargeSparseOffset) {
#ifndef _WIN32
    constexpr std::uint64_t offset = (std::uint64_t{1} << 32) + 7;
    std::ofstream output(path, std::ios::binary);
    output.seekp(static_cast<std::streamoff>(offset));
    output.put('z');
    output.close();
    ASSERT_TRUE(output.good());
    File input(path);
    std::array<std::byte, 2> out{};
    EXPECT_EQ(input.size(), offset + 1);
    EXPECT_EQ(input.read_at(offset - 1, out), 2u);
    EXPECT_EQ(out[0], std::byte{0});
    EXPECT_EQ(out[1], std::byte{'z'});
#else
    GTEST_SKIP() << "This sparse fixture requires POSIX hole creation";
#endif
}

TEST_F(FileTest, BadSourcesTruncationAndCancellation) {
    EXPECT_THROW((void)File(dir / "missing"), std::system_error);
    EXPECT_THROW((void)File(fs::path(std::string("bad\0path", 8))), std::invalid_argument);
    EXPECT_ANY_THROW((void)File(dir));
    File input(path);
    std::array<std::byte, 8> out{};
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW(input.read_at(1, out, stop.get_token()), std::system_error);
    fs::resize_file(path, 4);
    EXPECT_THROW(input.read_at(0, out), std::system_error);
    fs::resize_file(path, 0);
    EXPECT_EQ(File(path).read_at(0, out), 0u);
}

} // namespace didpix::io
