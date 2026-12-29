#include <didpix/media/seq.hpp>
#include <gtest/gtest.h>

namespace didpix::media {

TEST(Sequence, LazyReverseRequestsPreserveGapsAndRepeats) {
    Stamp frames[]{{0}, {3}, {7}, {11}};
    Timeline t({}, frames);
    tensor::Tensor p(tensor::DType::u8, {1, 1}, 1);
    auto b = encode_image({p.read(), img::Format::gray});
    size_t calls = 0;
    auto open = [&](size_t i) -> std::optional<io::Reader> {
        ++calls;
        if (i == 1) {
            return {};
        }
        if (i == 2) {
            return io::Reader(std::span(b).first(10));
        }
        return io::Reader(b);
    };
    std::vector<FrameState> actual;
    auto sink = [&](SequenceFrame &&row) {
        actual.push_back(row.state);
        EXPECT_EQ(row.image.has_value(), row.state == FrameState::ready);
    };
    size_t bad[]{0, 4};
    EXPECT_THROW(sequence(t, bad, open, sink), std::out_of_range);
    EXPECT_EQ(calls, 0u);
    size_t requested[]{3, 2, 1, 3};
    sequence(t, requested, open, sink);
    EXPECT_EQ(calls, 4u);
    EXPECT_EQ(actual, (std::vector{FrameState::ready, FrameState::corrupt, FrameState::missing,
                                   FrameState::ready}));
}

} // namespace didpix::media
