#include <didpix/mask/overlap.hpp>
#include <didpix/mask/measure.hpp>
#include <didpix/mask/ops.hpp>
#include <didpix/mask/regions.hpp>
#include <didpix/buf/access.hpp>
#include <didpix/buf/size.hpp>
#include <utility>

namespace didpix::mask {

namespace {

Overlap score(Counts c) {
    // The three counts are disjoint, so their sum fits the checked grid.
    // Form the Dice denominator in floating point to avoid doubling uint64.
    const auto n = c.left_only + c.both + c.right_only;
    if (!n) {
        return {0, 0, 0, 0, std::nullopt, std::nullopt};
    }
    const auto both = static_cast<double>(c.both), total = static_cast<double>(n);
    return {c.left_only + c.both, c.right_only + c.both,    c.both, n,
            both / total,         2 * both / (total + both)};
}

} // namespace

Overlap overlap(const Dense &a, const Dense &b, const std::stop_token &stop) {
    return score(tally(a, b, stop));
}

Overlap overlap(const Runs &a, const Runs &b, const std::stop_token &stop) {
    return score(tally(a, b, stop));
}

Overlap overlap(const Tiles &a, const Tiles &b, TileBudget budget, const std::stop_token &stop) {
    if (a.shape() != b.shape()) {
        throw std::invalid_argument("Tiled mask shape mismatch");
    }
    Counts counts;
    const auto w = full(a.shape());
    if (a.block() == b.block()) {
        a.visit(
            w,
            [&](Cell index, const Runs &left) {
                if (const auto *right = b.find(index)) {
                    const auto local = tally(left, *right, stop);
                    counts.left_only += local.left_only;
                    counts.right_only += local.right_only;
                    counts.both += local.both;
                } else {
                    counts.left_only += count(left, stop);
                }
            },
            stop);
        b.visit(
            w,
            [&](Cell index, const Runs &right) {
                if (!a.find(index)) {
                    counts.right_only += count(right, stop);
                }
            },
            stop);
    } else {
        // Non-overlapping left windows count each shared cell once. A right
        // tile can extend into absent left tiles, so count its full mass once.
        a.visit(
            w,
            [&](Cell index, const Runs &left) {
                const auto local = tally(left, extract(b, a.bounds(index), budget, stop), stop);
                counts.both += local.both;
                counts.left_only += local.left_only;
            },
            stop);
        counts.right_only = count(b, stop) - counts.both;
    }
    return score(counts);
}

void overlap(std::span<const Runs> a, std::span<const Runs> b, std::span<Overlap> out,
             const std::stop_token &stop) {
    buf::check_batch(a, out);
    buf::check_batch(b, out);
    checkpoint(stop);
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = overlap(a[i], b[i], stop);
    }
}

void overlap(const Runs &ref, std::span<const Runs> candidates, std::span<Overlap> out,
             const std::stop_token &stop) {
    buf::check_batch(candidates, out);
    buf::disjoint(std::span{&ref, 1}, out);
    checkpoint(stop);
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = overlap(ref, candidates[i], stop);
    }
}

void overlap_pairs(std::span<const Runs> a, std::span<const Runs> b, std::span<const Pair> pairs,
                   std::span<Overlap> out, const std::stop_token &stop) {
    buf::check_batch(pairs, out);
    buf::disjoint(a, out);
    buf::disjoint(b, out);
    checkpoint(stop);
    for (std::size_t i = 0; i < out.size(); ++i) {
        auto [left, right] = pairs[i];
        if (left >= a.size() || right >= b.size()) {
            throw std::out_of_range("Mask pair index out of range");
        }
        out[i] = overlap(a[left], b[right], stop);
    }
}

void overlap_block(std::span<const Runs> a, std::span<const Runs> b, std::span<Overlap> out,
                   const std::stop_token &stop) {
    if (buf::mul(a.size(), b.size()) != out.size()) {
        throw std::invalid_argument("Mask overlap block size mismatch");
    }
    buf::disjoint(a, out);
    buf::disjoint(b, out);
    checkpoint(stop);
    if (out.empty()) {
        return;
    }
    // A self-comparison needs only the upper triangle. The two area
    // fields are directional, while intersection, union and ratios are not.
    if (a.data() == b.data() && a.size() == b.size()) {
        const auto n = a.size();
        for (std::size_t i = 0; i < n; ++i) {
            out[i * n + i] = score({0, count(a[i], stop), 0});
            for (std::size_t j = i + 1; j < n; ++j) {
                auto value = overlap(a[i], a[j], stop);
                out[i * n + j] = value;
                std::swap(value.left, value.right);
                out[j * n + i] = value;
            }
        }
        return;
    }
    std::size_t i = 0;
    for (const auto &left : a) {
        for (const auto &right : b) {
            out[i++] = overlap(left, right, stop);
        }
    }
}

} // namespace didpix::mask
