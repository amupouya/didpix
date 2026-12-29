#include <didpix/eval/confusion.hpp>

#include <unordered_set>
#include <stdexcept>

namespace didpix::eval {
Confusion confusion(std::span<const Observation> rows, size_t max_errors, std::stop_token stop) {
    Confusion out{};
    std::unordered_set<Id> samples;
    for (const auto &row : rows) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Confusion cancelled");
        }
        samples.insert(row.sample);
        if (row.ignore) {
            ++out.ignored;
            continue;
        }
        ++out.observed;
        ++out.cells[{row.truth, row.prediction}];
        auto &c = out.classes[row.truth];
        if (row.prediction == row.truth) {
            ++c.tp;
            ++out.micro.tp;
            continue;
        }
        ++c.fn;
        ++out.micro.fn;
        if (row.prediction) {
            ++out.classes[*row.prediction].fp;
            ++out.micro.fp;
        }
        if (out.errors.size() < max_errors) {
            out.errors.push_back(row);
        } else {
            ++out.omitted;
        }
    }
    out.samples = samples.size();
    out.accuracy = ratio(out.micro.tp, out.observed, Missing::no_samples);
    long double f1 = 0, iou = 0;
    for (const auto &[id, c] : out.classes) {
        auto m = rates(c);
        f1 += *m.f1.value;
        iou += *m.iou.value;
    }
    out.macro_f1 = ratio(f1, out.classes.size(), Missing::no_classes);
    out.mean_iou = ratio(iou, out.classes.size(), Missing::no_classes);
    return out;
}
} // namespace didpix::eval
