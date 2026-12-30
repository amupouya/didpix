#pragma once
#include <didpix/apps/debugger/diff.hpp>

namespace didpix::apps::debugger {
/// Compare resolved timeline rows without repeating the port lookups.
Difference diff_rows(const Timeline &a, size_t i, const Timeline &b, size_t j,
                     tensor::Tolerance tolerance, const std::stop_token &stop);
} // namespace didpix::apps::debugger
