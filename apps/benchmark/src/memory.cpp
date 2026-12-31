#include <didpix/apps/benchmark/memory.hpp>
#include <stdexcept>

namespace didpix::apps::benchmark {
void validate(const Memory &m) {
    if (m.kind < Counter::process_rss || m.kind > Counter::device_used || m.source.empty() ||
        m.peak < m.baseline || m.last < m.first || !m.readings ||
        (m.readings == 1 && (m.first != m.last || m.peak != m.baseline)) ||
        (!m.period && (m.kind == Counter::process_rss || m.kind == Counter::device_used))) {
        throw std::invalid_argument("Invalid memory evidence");
    }
}

Memory baseline(Counter kind, std::string source, Tick period, uint64_t bytes, Tick at) {
    Memory m{kind, std::move(source), period, bytes, bytes, at, at, 1};
    validate(m);
    return m;
}

void observe(Memory &m, Tick at, uint64_t bytes) {
    validate(m);
    if (at < m.last || m.readings == UINT64_MAX) {
        throw std::invalid_argument("Invalid observation sequence");
    }
    m.last = at;
    m.peak = std::max(m.peak, bytes);
    ++m.readings;
}

uint64_t Memory::growth() const {
    validate(*this);
    return peak - baseline;
}

bool comparable(const Memory &a, const Memory &b) {
    validate(a);
    validate(b);
    return a.kind == b.kind && a.source == b.source && a.period == b.period && a.readings > 1 &&
           b.readings > 1;
}
} // namespace didpix::apps::benchmark
