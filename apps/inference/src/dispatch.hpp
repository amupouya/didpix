#pragma once
#include <didpix/predict/run.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::apps::inference::detail {
/// Build only the current batch. Consumers own their retained metadata
/// and receive each complete execution before the next request is made.
template <class Prepare, class Receive>
size_t dispatch(const predict::Worker &worker, size_t total, Prepare prepare, Receive receive,
                predict::Budget budget, std::stop_token stop) {
    if (!budget.items) {
        throw std::invalid_argument("Invalid batch capacity");
    }
    std::vector<predict::Request> batch;
    batch.reserve(std::min(total, budget.items));
    size_t done = 0;
    while (done < total && !stop.stop_requested()) {
        const auto count = std::min(budget.items, total - done);
        prepare(batch, done, count);
        receive(done, predict::run(worker, std::span(batch).first(count), budget, stop));
        done += count;
    }
    return done;
}
} // namespace didpix::apps::inference::detail
