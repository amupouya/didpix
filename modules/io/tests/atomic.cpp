#include <didpix/io/atomic.hpp>
#include <gtest/gtest.h>
#include <array>
#include <fstream>
#include <future>
#include <latch>
#include <random>
#include <stdexcept>
#include <utility>

namespace didpix::io {

namespace fs = std::filesystem;

namespace {

std::span<const std::byte> bytes(std::string_view text) {
    return std::as_bytes(std::span(text));
}

std::string contents(const fs::path &path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Cannot read fixture");
    }
    return {std::istreambuf_iterator<char>(input), {}};
}

struct AtomicTest : testing::Test {
    fs::path dir, path;

    void SetUp() override {
        auto candidate =
            fs::temp_directory_path() / ("didpix-atomic-" + std::to_string(std::random_device{}()));
        ASSERT_TRUE(fs::create_directory(candidate));
        dir = std::move(candidate);
        path = dir / u8"output-λ.bin";
    }

    std::size_t entries() const {
        return static_cast<std::size_t>(
            std::distance(fs::directory_iterator(dir), fs::directory_iterator{}));
    }

    void TearDown() override {
        if (dir.empty()) {
            return;
        }
        std::error_code ec;
        fs::remove_all(dir, ec);
        EXPECT_FALSE(ec);
    }
};

TEST_F(AtomicTest, ExistingTargetAndOpenReader) {
    save(path, bytes("old"));
    EXPECT_THROW(save(path, bytes("new")), std::system_error);
    EXPECT_EQ(contents(path), "old");
    File old(path);
    std::array<std::byte, 3> buffer{};
    auto producer = [&](const Sink &sink) {
        sink(bytes("first"));
        EXPECT_EQ(contents(path), "old");
        sink(bytes("second"));
    };
    EXPECT_EQ(io::atomic(path, 11, producer, Publish::replace), 11u);
    EXPECT_EQ(contents(path), "firstsecond");
    EXPECT_EQ(old.read_at(0, buffer), 3u);
    EXPECT_EQ(buffer[0], std::byte{'o'});
    EXPECT_EQ(entries(), 1u);
}

TEST_F(AtomicTest, NoPrefixOnFailureOrSwallowedError) {
    save(path, bytes("original"));
    auto fail = [](const Sink &sink) {
        sink(bytes("partial"));
        throw std::runtime_error("Producer failed");
    };
    EXPECT_THROW(io::atomic(path, 20, fail, Publish::replace), std::runtime_error);
    auto overflow = [](const Sink &sink) {
        sink(bytes("abc"));
        try {
            sink(bytes("de"));
        } catch (const std::length_error &) {
        }
    };
    EXPECT_THROW(io::atomic(path, 4, overflow, Publish::replace), std::length_error);
    EXPECT_EQ(contents(path), "original");
    EXPECT_EQ(entries(), 1u);
}

TEST_F(AtomicTest, CancelBeforePublication) {
    std::stop_source stop;
    auto producer = [&](const Sink &sink) {
        sink(bytes("complete"));
        stop.request_stop();
    };
    EXPECT_THROW(io::atomic(path, 8, producer, Publish::create, stop.get_token()),
                 std::system_error);
    EXPECT_EQ(entries(), 0u);
    EXPECT_THROW(save(path, {}, Publish::create, stop.get_token()), std::system_error);
    save(path, {});
    EXPECT_EQ(fs::file_size(path), 0u);
    EXPECT_EQ(entries(), 1u);
}

TEST_F(AtomicTest, ConcurrentCreatorsHaveExactlyOneWinner) {
    std::latch ready(2);
    auto create = [&](std::string_view payload) {
        ready.count_down();
        ready.wait();
        try {
            save(path, bytes(payload));
            return true;
        } catch (const std::system_error &e) {
            if (e.code() != std::errc::file_exists) {
                throw;
            }
            return false;
        }
    };
    auto a = std::async(std::launch::async, create, "alpha");
    auto b = std::async(std::launch::async, create, "beta");
    bool first = a.get(), second = b.get();
    EXPECT_NE(first, second);
    EXPECT_EQ(contents(path), first ? "alpha" : "beta");
    EXPECT_EQ(entries(), 1u);
}

TEST_F(AtomicTest, TransferAcrossWriteBoundaries) {
    std::string payload(2 * 1024 * 1024 + 31, 'x');
    payload[0] = '\0';
    payload[1048576] = '!';
    payload.back() = 'z';
    save(path, bytes(payload));
    EXPECT_EQ(contents(path), payload);
    Reader input{File(path)};
    std::array<std::byte, 8191> scratch{};
    auto copy = [&](const Sink &sink) { transfer(input, input.remaining(), scratch, sink); };
    auto other = dir / "copy.bin";
    EXPECT_EQ(io::atomic(other, payload.size(), copy), payload.size());
    EXPECT_EQ(contents(other), payload);
    EXPECT_EQ(entries(), 2u);
}

TEST_F(AtomicTest, InvalidTargetsAndDirectoryCollision) {
    EXPECT_THROW(save(dir / "missing" / "child", {}), std::system_error);
    EXPECT_THROW(save(dir / "..", {}), std::invalid_argument);
    EXPECT_THROW(save(dir / fs::path(std::string("abc\0x", 5)), {}), std::invalid_argument);
    EXPECT_THROW(io::atomic(path, 0, {}), std::invalid_argument);
    EXPECT_THROW(save(path, {}, static_cast<Publish>(80)), std::invalid_argument);
    ASSERT_TRUE(fs::create_directory(path));
    EXPECT_THROW(save(path, bytes("payload"), Publish::replace), std::system_error);
    EXPECT_TRUE(fs::is_directory(path));
    EXPECT_EQ(entries(), 1u);
}

#ifndef _WIN32

TEST_F(AtomicTest, ReplaceLinkEntryNeverItsReferent) {
    auto referent = dir / "source";
    fs::create_symlink(referent, path);
    EXPECT_THROW(save(path, bytes("ignored")), std::system_error);
    EXPECT_FALSE(fs::exists(referent));
    save(referent, bytes("original"));
    save(path, bytes("replacement"), Publish::replace);
    EXPECT_FALSE(fs::is_symlink(path));
    EXPECT_EQ(contents(path), "replacement");
    EXPECT_EQ(contents(referent), "original");
    EXPECT_EQ(entries(), 2u);
}
#endif

} // namespace

} // namespace didpix::io
