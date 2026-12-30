#include <didpix/apps/playground/output.hpp>

namespace didpix::apps::playground {

Result output(const Preview &preview, Original original, size_t limit, std::stop_token stop) {
    if (preview.source() != original.ref || preview.input() != describe(original.image)) {
        throw std::invalid_argument("Original revision or image signature changed");
    }
    // Even a full-frame preview may already contain the transformation.
    auto pixels = original.image.bytes();
    auto storage = preview.view().storage();
    std::less<const std::byte *> before;
    if (before(pixels.data(), storage.data() + storage.size()) &&
        before(storage.data(), pixels.data() + pixels.size())) {
        throw std::invalid_argument("Cannot replay from preview pixels");
    }
    return run(Plan(preview.recipe(), preview.input(), limit), original, {}, stop);
}

} // namespace didpix::apps::playground
