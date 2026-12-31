#pragma once

/// @file
/// @brief Bounded detector batches and lazy source-space crop planning.
#include <didpix/predict/run.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::predict {
struct Grid {
    int width, height, overlap_x = 0, overlap_y = 0;
    size_t limit = 4096;
};

/// One descriptor for all windows, including sources too large to decode at once.
class Windows {
public:
    Windows(int width, int height, Grid grid);

    [[nodiscard]] size_t size() const noexcept { return nx_ * ny_; }

    [[nodiscard]] Window operator[](size_t index) const;

private:
    int right_, bottom_;
    Grid grid_;
    size_t nx_, ny_;
};

/// Build only the current batch. Consumers own their retained metadata
/// and receive each complete execution before the next request is made.
template <class Prepare, class Receive>
size_t dispatch(const predict::Worker &worker, size_t total, Prepare prepare, Receive receive,
                predict::Budget budget, std::stop_token stop) {
    if (!budget.items) {
        throw std::invalid_argument("Invalid batch capacity");
    }
    Workspace workspace;
    std::vector<predict::Request> batch;
    batch.reserve(std::min(total, budget.items));
    size_t done = 0;
    while (done < total && !stop.stop_requested()) {
        const auto count = std::min(budget.items, total - done);
        prepare(batch, done, count);
        if (batch.size() < count || batch.size() > budget.items) {
            throw std::invalid_argument("Invalid prepared batch size");
        }
        receive(done,
                predict::run_with(workspace, worker, std::span(batch).first(count), budget, stop));
        done += count;
    }
    return done;
}

/// Reuse one image and a bounded request buffer for a complete tiled pass.
/// Receivers see the total count, active requests and output, including the short tail.
template <class Receive>
void dispatch_tiles(const Worker &worker, pipe::Origin origin, img::View image, Grid grid,
                    Receive receive, Budget budget = {}, std::stop_token stop = {}) {
    const Windows plan(image.cols(), image.rows(), grid);
    std::span<const Request> active;
    auto prepare = [&](std::vector<Request> &batch, size_t first, size_t count) {
        if (batch.empty()) {
            batch.assign(count, Request{0, origin, image});
        }
        active = std::span(batch).first(count);
        for (size_t i = 0; i < count; ++i) {
            batch[i].id = batch[i].tile = first + i + 1;
            batch[i].crop = plan[first + i];
        }
    };
    auto collect = [&](size_t, Execution &&output) {
        receive(plan.size(), active, std::move(output));
    };
    const auto done = dispatch(worker, plan.size(), prepare, collect, budget, stop);
    if (done != plan.size() || stop.stop_requested()) {
        throw std::runtime_error("Incomplete tile coverage");
    }
}
} // namespace didpix::predict
