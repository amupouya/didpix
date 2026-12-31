#include <didpix/apps/benchmark/run.hpp>
#include <atomic>
#include <chrono>
#include <thread>
#include <stdexcept>

namespace didpix::apps::benchmark {
namespace {
Tick monotonic() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

Tick delta(Tick end, Tick start) {
    if (end < start) {
        throw std::invalid_argument("Non-monotonic clock");
    }
    return end - start;
}

Observation invoke(Worker &worker, size_t lane, const Workload &w, Window batch, Phase phase,
                   const Hooks &h, Tick origin) {
    Observation o{batch.first, batch.count, lane, 0, 0, {}, {}};
    if (batch.first > w.samples.size() || batch.count > w.samples.size() - batch.first) {
        throw std::invalid_argument("Invalid prepared batch");
    }
    auto rows = std::span(w.samples).subspan(batch.first, batch.count);
    const auto start = h.now();
    o.start = delta(start, origin);
    try {
        worker.invoke({rows, batch.first, phase, h.stop, h.now, start, o.trace, o.receipts});
    } catch (const std::exception &) {
        o.receipts.assign(batch.count,
                          {h.stop.stop_requested() ? Status::cancelled : Status::failed});
    }
    o.elapsed = delta(h.now(), start);
    return o;
}

bool completed(const Observation &o) {
    for (auto &r : o.receipts) {
        if (r.status != Status::done) {
            return false;
        }
    }
    return true;
}

void prepare(Run &record, std::vector<Worker> &pool, const Factory &factory, size_t index,
             const Plan &p, const Hooks &h) {
    const auto &batches = p.cases[index].layout->batches;
    pool.reserve(record.spec.workers);
    for (size_t lane = 0; lane < record.spec.workers; ++lane) {
        if (h.stop.stop_requested()) {
            return;
        }
        auto &s = record.startup.emplace_back();
        const auto start = h.now();
        auto &worker = pool.emplace_back(factory(index, lane));
        s.setup = delta(h.now(), start);
        s.fresh = worker.fresh;
        s.read = worker.read;
        s.construct = worker.construct;
        if (!worker.invoke) {
            throw std::invalid_argument("Missing worker");
        }
        for (size_t i = 0; i <= p.protocol.warmups; ++i) {
            if (h.stop.stop_requested()) {
                return;
            }
            auto o = invoke(worker, lane, p.workload, batches[(lane + i) % batches.size()],
                            i ? Phase::warmup : Phase::first, h, start);
            validate(o, UINT64_MAX);
            if (!completed(o)) {
                throw std::runtime_error("Worker startup failed");
            }
            if (i) {
                s.warmups.push_back(o.elapsed);
            } else {
                s.first = o.elapsed;
            }
        }
    }
}

Block measure(const Plan &p, Trial t, std::vector<Worker> &pool, const Hooks &h) {
    const auto &windows = p.cases[t.index].layout->batches;
    Block b;
    b.index = t.block;
    b.samples.resize(windows.size());
    std::atomic_size_t next = 0;
    std::atomic_bool failed = false;
    auto finish = h.monitor ? h.monitor(t) : std::function<std::vector<Memory>(Tick)>{};
    const auto start = h.now();
    auto work = [&](size_t lane) {
        try {
            size_t sequential = 0;
            while (!h.stop.stop_requested() && !failed.load(std::memory_order_relaxed)) {
                const auto i =
                    pool.size() == 1 ? sequential++ : next.fetch_add(1, std::memory_order_relaxed);
                if (i >= windows.size()) {
                    return;
                }
                auto &o = b.samples[i];
                o = invoke(pool[lane], lane, p.workload, windows[i], Phase::steady, h, start);
                for (auto &r : o.receipts) {
                    if (r.status == Status::failed || r.status == Status::cancelled) {
                        failed = true;
                    }
                }
            }
        } catch (...) {
            failed = true;
        }
    };
    if (pool.size() == 1) {
        work(0);
    } else {
        std::vector<std::jthread> threads;
        for (size_t lane = 1; lane < pool.size(); ++lane) {
            threads.emplace_back(work, lane);
        }
        work(0);
    }
    b.wall = delta(h.now(), start);
    if (finish) {
        b.memory = finish(b.wall);
    }
    size_t count = 0;
    for (const auto &o : b.samples) {
        if (!o.count) {
            break;
        }
        validate(o, b.wall);
        ++count;
    }
    b.samples.resize(count);
    if (h.stop.stop_requested()) {
        b.issue = "Cancelled";
    } else if (failed || count != windows.size()) {
        b.issue = "Worker failed";
    }
    return b;
}
} // namespace

Experiment run(Plan p, const Factory &factory, Hooks h) {
    if (!factory) {
        throw std::invalid_argument("Missing factory");
    }
    for (const auto &c : p.cases) {
        if (!c.layout || c.layout->batches.empty() ||
            c.layout->total.items != p.workload.samples.size() || c.spec.workers == 0 ||
            (c.excluded.empty() && c.spec.workers > p.protocol.max_workers)) {
            throw std::invalid_argument("Invalid prepared plan");
        }
    }
    if (!h.now) {
        h.now = monotonic;
    }
    Experiment x{{}, p.protocol, {}};
    std::vector<std::vector<Worker>> pools(p.cases.size());
    for (const auto &c : p.cases) {
        auto &record = x.runs.emplace_back();
        record.spec = c.spec;
        record.excluded = c.excluded;
    }
    for (auto t : p.order) {
        auto &r = x.runs.at(t.index);
        if (!r.issue.empty() || !r.excluded.empty()) {
            continue;
        }
        if (h.stop.stop_requested()) {
            r.issue = "Cancelled";
            continue;
        }
        auto &pool = pools[t.index];
        try {
            if (pool.empty()) {
                prepare(r, pool, factory, t.index, p, h);
            }
            if (h.stop.stop_requested()) {
                r.issue = "Cancelled";
                continue;
            }
            auto &b = r.blocks.emplace_back(measure(p, t, pool, h));
            r.issue = b.issue;
            if (h.progress) {
                h.progress(t, b);
            }
        } catch (const std::exception &) {
            r.issue = h.stop.stop_requested()        ? "Cancelled"
                      : pool.size() < r.spec.workers ? "Setup failed"
                                                     : "Measurement failed";
        }
    }
    for (size_t i = 0; i < pools.size(); ++i) {
        if (pools[i].empty()) {
            continue;
        }
        const auto start = h.now();
        pools[i].clear();
        x.runs[i].teardown = delta(h.now(), start);
    }
    x.workload = std::move(p.workload);
    return x;
}
} // namespace didpix::apps::benchmark
