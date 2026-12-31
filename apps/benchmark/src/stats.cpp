#include <didpix/apps/benchmark/stats.hpp>
#include <algorithm>
#include <stdexcept>

namespace didpix::apps::benchmark {
bool complete(const Block &b, const Layout &layout, size_t workers) {
    bool ready = b.issue.empty() && b.wall && b.samples.size() == layout.batches.size();
    if (b.samples.size() > layout.batches.size()) {
        throw std::invalid_argument("Extra batches");
    }
    for (size_t i = 0; i < b.samples.size(); ++i) {
        auto &o = b.samples[i];
        auto &w = layout.batches[i];
        if (o.worker >= workers || o.first != w.first || o.count != w.count) {
            throw std::invalid_argument("Unplanned row or lane");
        }
        validate(o, b.wall);
        for (auto &receipt : o.receipts) {
            ready &= receipt.status == Status::done;
        }
    }
    for (auto &m : b.memory) {
        validate(m);
        if (m.last > b.wall) {
            throw std::invalid_argument("Memory outside block");
        }
    }
    return ready;
}

Distribution distribution(std::vector<Tick> v) {
    Distribution d{};
    d.count = v.size();
    if (v.empty()) {
        return d;
    }
    std::sort(v.begin(), v.end());
    const auto mid = (v.size() - 1) / 2;
    const Tick m = v[mid];
    d.median = m;
    if (v.size() >= 200) {
        d.p95 = v[v.size() - 1 - v.size() / 20];
    }
    if (v.size() >= 1000) {
        d.p99 = v[v.size() - 1 - v.size() / 100];
    }
    for (auto &x : v) {
        x = x > m ? x - m : m - x;
    }
    std::nth_element(v.begin(), v.begin() + mid, v.end());
    d.mad = v[mid];
    return d;
}

std::optional<double> per_second(uint64_t units, Tick elapsed) {
    if (!elapsed || !units) {
        return {};
    }
    return static_cast<double>(units) * 1e9 / elapsed;
}

namespace {
void account(Summary &s, Units u, Receipt r, std::vector<Tick> &times) {
    s.offered = s.offered + u;
    switch (r.status) {
    case Status::done:
        s.completed = s.completed + u;
        s.late += r.late;
        if (r.latency) {
            times.push_back(*r.latency);
        }
        break;
    case Status::rejected:
        ++s.rejected;
        break;
    case Status::failed:
        ++s.failed;
        break;
    case Status::cancelled:
        ++s.cancelled;
        break;
    case Status::dropped:
        ++s.dropped;
        break;
    }
}
} // namespace

Summary summarize(const Workload &w, std::span<const Block> blocks) {
    Summary s{};
    std::vector<Tick> batches, requests;
    std::map<Timing, std::vector<Tick>> stages;
    for (const auto &b : blocks) {
        if (b.wall > UINT64_MAX - s.wall) {
            throw std::overflow_error("Elapsed time overflow");
        }
        s.wall += b.wall;
        size_t next = 0;
        bool incomplete = !b.issue.empty() || !b.wall;
        for (const auto &m : b.memory) {
            validate(m);
            if (m.last > b.wall) {
                throw std::invalid_argument("Memory outside block");
            }
        }
        for (const auto &o : b.samples) {
            validate(o, b.wall);
            if (o.first != next || o.count > w.samples.size() - next) {
                throw std::invalid_argument("Unexpected sample range");
            }
            ++s.batches[o.count];
            const auto prior = s.completed.items;
            for (size_t i = 0; i < o.count; ++i) {
                account(s, w.samples[next++].units, o.receipts.empty() ? Receipt{} : o.receipts[i],
                        requests);
            }
            if (s.completed.items - prior != o.count) {
                incomplete = true;
                continue;
            }
            batches.push_back(o.elapsed);
            for (auto e : o.trace.events()) {
                stages[{e.stage, e.clock, e.completion}].push_back(e.end - e.begin);
            }
        }
        s.incomplete += incomplete || next != w.samples.size();
    }
    s.accepted = s.offered.items - s.rejected;
    s.batch = distribution(std::move(batches));
    s.request = distribution(std::move(requests));
    for (auto &[key, v] : stages) {
        s.stages.emplace(key, distribution(std::move(v)));
    }
    return s;
}
} // namespace didpix::apps::benchmark
