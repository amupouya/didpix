#pragma once

#include <didpix/apps/converter/batch.hpp>

namespace didpix::apps::converter::detail {

// Both storage paths validate the same plan, then establish identity from
// independent evidence before attributing any label error to a source row.
const Sidecar &verify_inputs(const Plan &, const Mapping &, double, const fmt::yolo_txt::Limits &);
Verification verify_rows(const Plan &, const Mapping &, const io::Reader &, double,
                         const fmt::yolo_txt::Limits &);

using Readback = std::function<Verification(const Plan &, const Mapping &, double,
                                            const fmt::yolo_txt::Limits &)>;

Batch run_batch(std::span<const Plan>, std::span<const Request>, const Mapping &, const Store &,
                const Readback &, const BatchOptions &, const std::function<void()> &finish = {});
} // namespace didpix::apps::converter::detail
