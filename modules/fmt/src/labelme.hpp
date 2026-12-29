#pragma once
#include <didpix/fmt/labelme.hpp>
#include <system_error>
namespace didpix::fmt::labelme::detail {
inline constexpr std::array<std::string_view, 7> kinds = {
    "rectangle", "polygon", "line", "linestrip", "point", "circle", "mask"};
inline void poll(const Limits &l) {
    if (l.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}
inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("LabelMe resource limit");
    }
}
void validate(const Shape &shape, mask::Shape extent, std::optional<size_t> index,
              const Limits &limits);
void validate(const Document &document, const Limits &limits);
void extension(std::string_view raw, const Limits &l);
std::string base64(const Bytes &data, const Limits &l);
Bytes binary(std::string_view text, size_t &remaining, const Limits &l);
uint64_t emit(const Document &d, const io::Sink &sink, const Limits &l, uint64_t *accepted);
} // namespace didpix::fmt::labelme::detail
