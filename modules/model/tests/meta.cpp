#include <didpix/model/meta.hpp>
#include <gtest/gtest.h>

namespace didpix::model {
namespace {
const std::array text{'x', 'a', 'b', 'c'};

io::Reader source() {
    io::Reader r(std::as_bytes(std::span(text)));
    r.seek(1);
    return r;
}
} // namespace

TEST(Meta, SnapshotHashesOnlyTheBoundedWindow) {
    const Artifact artifact(source(), 3);
    EXPECT_EQ(artifact.digest(),
              "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    EXPECT_THROW((void)Artifact(source(), 2), std::exception);
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)Artifact(source(), 3, stop.get_token()), std::system_error);
}

TEST(Meta, SharedSidecarSlicesAndWholeFileChecksum) {
    Files files;
    files.try_emplace("dir/w", source());
    Properties props{{"location", "dir/w"},
                     {"offset", "1"},
                     {"checksum", "a9993e364706816aba3e25717850c26c9cd0d89d"}};
    std::array manifest{external("a", props, 2), external("b", props, 1)};
    EXPECT_EQ(manifest[0].range, io::Range(1, 2));
    verify(manifest, files);
    EXPECT_THROW(verify(manifest, {}), std::invalid_argument);
    manifest[0].checksum[0] = '0';
    EXPECT_THROW(verify(manifest, files), std::invalid_argument);
    manifest[0] = external("a", props, 3);
    EXPECT_THROW(verify(manifest, files), std::invalid_argument);
}

TEST(Meta, RejectAbsoluteLocationsTraversalAndInvalidRanges) {
    for (auto path : {"", "/root", "../w", "a/../b", "C:/w", "https://w", "dir//file", "a\\b"}) {
        EXPECT_THROW((void)external("w", {{"location", path}}, 2), std::invalid_argument);
    }
    EXPECT_THROW((void)external("w", {{"location", "w"}, {"length", "7"}}, 8),
                 std::invalid_argument);
    EXPECT_THROW((void)external("w", {{"location", "w"}, {"offset", "-1"}}, 8),
                 std::invalid_argument);
    EXPECT_THROW((void)external("w", {{"location", "w"}, {"offset", "18446744073709551615"}}, 8),
                 std::exception);
}
} // namespace didpix::model
