#include <didpix/media/encoded.hpp>
#include <algorithm>
#include <array>
#include <system_error>

namespace didpix::media {

void Limits::checkpoint() const {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

std::size_t Limits::check(std::uint64_t n, std::size_t width, std::size_t ceiling) const {
    checkpoint();
    if (!width || n > ceiling / width) {
        throw std::length_error("Media limit exceeded");
    }
    return static_cast<std::size_t>(n) * width;
}

// A memory reader can lend its bytes. Other sources need an owned buffer for the lifetime of
// the codec call.
Input::Input(io::Reader source, const Limits &limits) {
    limits.check(source.remaining(), 1, limits.encoded);
    if (auto mem = source.borrowed()) {
        borrowed_ = *mem;
    } else {
        owned_ = source.take(source.remaining(), limits.encoded, limits.stop);
    }
}

std::span<const std::byte> Input::bytes() const & {
    return owned_.empty() ? borrowed_ : std::span<const std::byte>(owned_);
}

Capabilities capabilities(Format format) noexcept {
    switch (format) {
    case Format::tiff:
        return {true, true, true, false};
    case Format::iso:
    case Format::avi:
        return {true, false, false, true};
    case Format::matroska:
        return {true, true, false, true};
    case Format::png:
    case Format::jpeg:
    case Format::webp:
    case Format::npy:
    case Format::npz:
    case Format::raw:
    case Format::ply:
    case Format::pcd:
    case Format::las:
    case Format::laz:
    case Format::obj:
    case Format::glb:
    case Format::gltf:
        return {true, true};
    default:
        return {};
    }
}

namespace {
Format identify(std::span<const std::byte> bytes) {
    using namespace std::literals;
    const auto n = bytes.size();
    if (!n) {
        return Format::unknown;
    }
    std::string_view s(reinterpret_cast<const char *>(bytes.data()), n);
    if (s.starts_with("\x89PNG\r\n\x1a\n"sv)) {
        return Format::png;
    }
    if (s.starts_with("\xff\xd8\xff"sv)) {
        return Format::jpeg;
    }
    if (s.starts_with("II*\0"sv) || s.starts_with("MM\0*"sv) || s.starts_with("II+\0"sv) ||
        s.starts_with("MM\0+"sv)) {
        return Format::tiff;
    }
    if (s.starts_with("\x93NUMPY"sv)) {
        return Format::npy;
    }
    if (s.starts_with("PK\3\4"sv) || s.starts_with("PK\5\6"sv)) {
        return Format::zip;
    }
    if (s.starts_with("RIFF") && n >= 12) {
        if (s.substr(8, 4) == "WEBP") {
            return Format::webp;
        }
        if (s.substr(8, 4) == "AVI ") {
            return Format::avi;
        }
    }
    if (n >= 8 && s.substr(4, 4) == "ftyp") {
        return Format::iso;
    }
    if (s.starts_with("\x1a\x45\xdf\xa3"sv)) {
        return Format::matroska;
    }
    if (s.starts_with("ply\n") || s.starts_with("ply\r\n")) {
        return Format::ply;
    }
    if (s.starts_with("# .PCD") || (s.starts_with("VERSION ") && s.find("\nFIELDS ") != s.npos)) {
        return Format::pcd;
    }
    if (s.starts_with("LASF") && n > 104) {
        return (static_cast<unsigned char>(s[104]) & 128) ? Format::laz : Format::las;
    }
    if (s.starts_with("glTF")) {
        return Format::glb;
    }
    return Format::unknown;
}

// The prefix belongs to the caller so an image read can reuse it.
std::span<const std::byte> prefix(io::Reader &input, const Limits &limits,
                                  std::array<std::byte, 512> &scratch) {
    limits.checkpoint();
    const auto capacity = std::min(limits.header, scratch.size());
    if (auto bytes = input.borrowed()) {
        return bytes->first(std::min(capacity, bytes->size()));
    }
    auto head = std::span(scratch).first(capacity);
    return head.first(input.read(head, limits.stop));
}
} // namespace

Format probe(io::Reader input, const Limits &limits) {
    std::array<std::byte, 512> scratch;
    return identify(prefix(input, limits, scratch));
}

EncodedImage::EncodedImage(io::Reader input, Limits limits) : limits_(limits) {
    const auto length = input.remaining();
    std::array<std::byte, 512> scratch;
    auto head = prefix(input, limits_, scratch);
    format_ = identify(head);
    if (format_ != Format::png && format_ != Format::jpeg && format_ != Format::webp) {
        return;
    }
    auto count = limits_.check(length, 1, limits_.encoded);
    if (auto bytes = input.borrowed()) {
        borrowed_ = *bytes;
        return;
    }
    owned_.resize(count);
    std::ranges::copy(head, owned_.begin());
    input.exact(std::span(owned_).subspan(head.size()), limits_.stop);
}

Format hint(std::string_view path) {
    auto dot = path.find_last_of('.');
    if (dot == path.npos || path.size() - dot > 9) {
        return Format::unknown;
    }
    std::string ext(path.substr(dot + 1));
    for (auto &c : ext) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    static constexpr std::pair<std::string_view, Format> types[]{
        {"png", Format::png},       {"jpg", Format::jpeg},  {"jpeg", Format::jpeg},
        {"tif", Format::tiff},      {"tiff", Format::tiff}, {"webp", Format::webp},
        {"npy", Format::npy},       {"npz", Format::npz},   {"raw", Format::raw},
        {"mp4", Format::iso},       {"mov", Format::iso},   {"mkv", Format::matroska},
        {"webm", Format::matroska}, {"avi", Format::avi},   {"ply", Format::ply},
        {"pcd", Format::pcd},       {"las", Format::las},   {"laz", Format::laz},
        {"obj", Format::obj},       {"gltf", Format::gltf}, {"glb", Format::glb}};
    for (auto [name, type] : types) {
        if (name == ext) {
            return type;
        }
    }
    return Format::unknown;
}

} // namespace didpix::media
