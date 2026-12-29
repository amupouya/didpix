#pragma once

#include <didpix/fmt/custom.hpp>
#include <rapidjson/pointer.h>
#include <map>
#include <set>
#include <system_error>

namespace didpix::fmt::custom::detail {

inline void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("Mapping resource limit");
    }
}

inline bool tabular(Format format) {
    return format == Format::csv || format == Format::tsv;
}

inline const std::string &target(const Field &f) {
    return f.output ? *f.output : f.input;
}

// Compile field locations once per specification. Each scan reuses the same field order for all
// rows.
struct Program {
    static const Program &get(const Mapping &m) { return *m.program_; }

    Spec spec;
    std::map<std::string, size_t, std::less<>> fields;
    std::set<std::string, std::less<>> labels;
    std::vector<rapidjson::Pointer> inputs, outputs;
    std::vector<size_t> groups;
    bool invertible = true;
    Program(Spec spec, const Limits &limits);
};

void validate(const Row &row, const Program &p, size_t index, const Limits &limits);
Cell parse_array(Text text, Type type, const Limits &limits);
std::string array(const Cell &value);

struct Scan {
    const Program &p;
    const Receive &receive;
    const Limits &limits;
    size_t count = 0;
    void add(Row row);
};

void csv(io::Reader input, Scan &scan);
void json(io::Reader input, Scan &scan);

struct Destination {
    const Program &p;
    const Limits &limits;
    const io::Sink &sink;
    uint64_t *accepted;
};

uint64_t csv(std::span<const Row> rows, Destination dest);
uint64_t json(std::span<const Row> rows, Destination dest);

} // namespace didpix::fmt::custom::detail
