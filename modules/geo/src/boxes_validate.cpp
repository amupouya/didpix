#include "boxes_ops.hpp"

namespace didpix::geo {

namespace {

template <class Box>
void inspect(std::span<const Box> input, std::span<BoxCheck> output, std::optional<XYXY> bounds) {
    box_detail::check_batch(input, output);
    if (bounds) {
        box_detail::require_valid(*bounds);
    }
    // A malformed row has no bounds verdict. Keep inspecting later rows.
    for (std::size_t i = 0; i < input.size(); ++i) {
        BoxCheck check{box_detail::issue(input[i]), std::nullopt};
        if (bounds && check.issue == BoxIssue::none) {
            check.in_bounds = box_detail::encloses(*bounds, input[i]);
        }
        output[i] = check;
    }
}

} // namespace

void validate(std::span<const XYXY> input, std::span<BoxCheck> output, std::optional<XYXY> bounds) {
    inspect(input, output, bounds);
}

void validate(std::span<const XYWH> input, std::span<BoxCheck> output, std::optional<XYXY> bounds) {
    inspect(input, output, bounds);
}

void validate(std::span<const CXCYWH> input, std::span<BoxCheck> output,
              std::optional<XYXY> bounds) {
    inspect(input, output, bounds);
}

} // namespace didpix::geo
