#include <didpix/apps/cleaner/batch.hpp>
#include <gtest/gtest.h>
#include <array>
#include <filesystem>
#include <fstream>
#include <random>

namespace didpix::apps::cleaner {

namespace {

media::Bytes png() {
    tensor::Tensor rgb(img::DType::u8, {2, 3, 3}, 18);
    return encode({rgb.read(), img::Format::rgb});
}

Readback copy_pair(const Corrected &item, std::span<const std::byte> bytes) {
    return {item.origin, {bytes.begin(), bytes.end()}, item.labels};
}

} // namespace

TEST(Batch, VerifyEachImmutablePairAndStopOnChangedEvidence) {
    auto src = png();
    std::vector<Job> jobs;
    for (unsigned i = 0; i < 32; ++i) {
        jobs.push_back({{i, 1}, io::Reader(src), {}, {{media::Format::webp}}, geo::Extent2{6, 4}});
    }
    Readback stored;
    auto stage = [&](auto &item, auto bytes) { stored = copy_pair(item, bytes); };
    auto result = run(jobs, stage, [&](auto) { return stored; });
    EXPECT_TRUE(result.passed());
    EXPECT_EQ(result.verified, 32u);
    auto broken = run(jobs, stage, [&](auto id) {
        if (id.source == 7) {
            stored.origin.revision++;
        }
        return stored;
    });
    EXPECT_FALSE(broken.passed());
    EXPECT_EQ(broken.verified, 7u);
    EXPECT_EQ(broken.staged, 8u);
    EXPECT_EQ(broken.check.issue, Issue::origin);
}

TEST(Batch, InvalidLateProfileAndCancellationPreventStaging) {
    auto src = png();
    Job jobs[]{{{1, 1}, io::Reader(src), {}},
               {{2, 1}, io::Reader(src), {}, {{media::Format::jpeg}}}};
    int calls = 0;
    auto stage = [&](auto &, auto) { ++calls; };
    auto reopen = [](auto) { return Readback{}; };
    EXPECT_THROW((void)run(jobs, stage, reopen), std::invalid_argument);
    jobs[1].output = {};
    EXPECT_THROW((void)run(jobs, stage, reopen, {.total_bytes = 1}), std::length_error);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)run(jobs, stage, reopen, {.media = {.stop = stop.get_token()}}),
                 std::exception);
    EXPECT_EQ(calls, 0);
}

TEST(Batch, ReadStoredExifOnceAndRemoveItFromTheNewPair) {
    tensor::Tensor rgb(img::DType::u8, {2, 3, 3}, 18);
    auto jpeg = encode({rgb.read(), img::Format::rgb}, {{media::Format::jpeg, 95, false}, 30});
    using namespace std::literals;
    auto exif = "\xff\xe1\0\x1e"
                "Exif\0\0II*\0\x08\0\0\0\1\0\x12\1\3\0\1\0\0\0\6\0\0\0"sv;
    auto block = std::as_bytes(std::span(exif));
    jpeg.insert(jpeg.begin() + 2, block.begin(), block.end());
    ann::Attachment box{2, {1, 2}, 1, {1}, geo::XYXY{0, 0, 1, 1}};
    pipe::Label label{{1, 3}, box, 5};
    Job job{{1, 3}, io::Reader(jpeg), {&label, 1}};
    Readback stored;
    auto result = run(
        {&job, 1}, [&](auto &item, auto bytes) { stored = copy_pair(item, bytes); },
        [&](auto) { return stored; });
    ASSERT_TRUE(result.passed());
    EXPECT_EQ(media::inspect_image(io::Reader(stored.bytes)).width, 2u);
    EXPECT_TRUE(media::metadata(io::Reader(stored.bytes)).segments.empty());
    EXPECT_EQ(std::get<geo::XYXY>(*stored.labels.at(0).geometry), (geo::XYXY{1, 0, 2, 1}));
    EXPECT_EQ(media::metadata(io::Reader(jpeg)).orientation, 6u);
}

TEST(Batch, PropagateSinkFailure) {
    auto src = png();
    Job job{{1, 2}, io::Reader(src), {}};
    EXPECT_THROW((void)run(
                     {&job, 1}, [](auto &, auto) { throw std::runtime_error("full"); },
                     [](auto) { return Readback{}; }),
                 std::runtime_error);
}

TEST(Batch, RejectPartialLineBeforeAnyStaging) {
    auto src = png();
    ann::Attachment path{2, {1, 2}, 1, {1}, ann::Line{{-1, 1}, {2, 1}}};
    pipe::Label label{{1, 3}, path, 5};
    Job job{{1, 3}, io::Reader(src), {&label, 1}};
    size_t calls = 0;
    EXPECT_THROW((void)run(
                     {&job, 1}, [&](auto &, auto) { ++calls; }, [](auto) { return Readback{}; }),
                 std::invalid_argument);
    EXPECT_EQ(calls, 0u);
}

TEST(Batch, DuplicateTargetsAndStaleMiddleLabelsFailBeforeStaging) {
    auto src = png();
    Job jobs[]{{{1, 1}, io::Reader(src), {}},
               {{2, 1}, io::Reader(src), {}},
               {{1, 1}, io::Reader(src), {}}};
    size_t written = 0;
    auto stage = [&](auto &, auto) { ++written; };
    auto reopen = [](auto) { return Readback{}; };
    EXPECT_THROW((void)run(jobs, stage, reopen), std::invalid_argument);
    jobs[2].origin.source = 3;
    ann::Attachment shape{2, {1, 2}, 1, {2}, geo::XYXY{0, 0, 1, 1}};
    pipe::Label stale{{2, 9}, shape, 5};
    jobs[1].labels = {&stale, 1};
    EXPECT_THROW((void)run(jobs, stage, reopen), std::invalid_argument);
    EXPECT_EQ(written, 0u);
}

TEST(Batch, MixedFileAndMemoryJobsShareABoundedPreflightWindow) {
    namespace fs = std::filesystem;
    auto dir =
        fs::temp_directory_path() / ("didpix-cleaner-" + std::to_string(std::random_device{}()));
    ASSERT_TRUE(fs::create_directory(dir));

    struct Cleanup {
        fs::path dir;

        ~Cleanup() {
            std::error_code ec;
            fs::remove(dir / "batch.png", ec);
            fs::remove(dir, ec);
        }
    } cleanup{dir};

    auto data = png();
    std::ofstream(dir / "batch.png", std::ios::binary)
        .write(reinterpret_cast<const char *>(data.data()), data.size());
    io::Reader file{io::File(dir / "batch.png")};
    Job jobs[]{
        {{3, 1}, io::Reader(data), {}}, {{2, 1}, file, {}}, {{1, 1}, file, {}}, {{4, 1}, file, {}}};
    Readback stored;
    size_t index = 0;
    auto stage = [&](auto &item, auto bytes) {
        EXPECT_EQ(item.origin, jobs[index++].origin);
        stored = copy_pair(item, bytes);
    };
    auto result =
        run(jobs, stage, [&](auto) { return stored; }, {.media = {.header = 2 * data.size()}});
    EXPECT_TRUE(result.passed());
    EXPECT_EQ(index, 4u);
}

TEST(Batch, DuplicateTargetsFailBeforeReadingAnInvalidSource) {
    auto empty = io::Reader(std::span<const std::byte>{});
    Job jobs[]{{{1, 1}, empty, {}}, {{1, 1}, empty, {}}};
    EXPECT_THROW((void)run(
                     jobs, [](auto &, auto) { FAIL(); }, [](auto) { return Readback{}; }),
                 std::invalid_argument);
}

} // namespace didpix::apps::cleaner
