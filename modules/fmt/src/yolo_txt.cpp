#include "yolo_txt.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>

namespace didpix::fmt::yolo_txt {

Invalid::Invalid(Issue item) : std::invalid_argument("Invalid YOLO row"), issue(item) {}

namespace {

using namespace detail;

struct Tokens {
    std::string_view remaining;

    std::string_view next() {
        auto start = remaining.find_first_not_of(" \t\r");
        if (start == remaining.npos) {
            return {};
        }
        remaining.remove_prefix(start);
        auto end = std::min(remaining.size(), remaining.find_first_of(" \t\r"));
        auto token = remaining.substr(0, end);
        remaining.remove_prefix(end);
        return token;
    }
};

template <class T>
bool number(std::string_view token, T &value) {
    auto end = token.data() + token.size();
    auto parsed = std::from_chars(token.data(), end, value);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}

struct Parser {
    Batch data;
    const Limits &limits;
    size_t capacity;
    const Receive &sink;
    bool strict;
    Report report{};
    std::vector<double> values{};
    size_t processed = 0;

    void flush() {
        if (data.rows.empty()) {
            return;
        }
        auto stats = inspect(data, limits);
        report.invalid += stats.invalid;
        for (auto &issue : stats.examples) {
            if (report.examples.size() < limits.examples) {
                report.examples.push_back(issue);
            }
        }
        if (sink) {
            sink(data);
        }
        data.rows.clear();
        data.boxes.clear();
        data.points.clear();
        data.third.clear();
        data.scores.clear();
    }

    void reject(Position p, Fault fault) {
        if (strict) {
            throw Invalid({p, fault});
        }
        // Keep bounded examples in source order even when a pending batch
        // contains finite outliers preceding this syntax error.
        if (report.examples.size() < limits.examples) {
            flush();
        }
        ++report.rejected;
        if (report.examples.size() < limits.examples) {
            report.examples.push_back({p, fault});
        }
    }

    void line(std::string_view text, Position p) {
        poll(limits);
        if (p.offset == 0 && text.starts_with("\xef\xbb\xbf")) {
            if (!limits.allow_bom) {
                throw Invalid({p, Fault::bom});
            }
            text.remove_prefix(3);
        }
        Tokens tokens{text};
        auto id = tokens.next();
        if (id.empty()) {
            return;
        }
        limit(processed >= limits.rows);
        ++processed;
        uint64_t category;
        if (!number(id, category)) {
            return reject(p, Fault::category);
        }
        values.clear();
        for (auto token = tokens.next(); !token.empty(); token = tokens.next()) {
            if (!(values.size() % 2048)) {
                poll(limits);
            }
            double value;
            if (!number(token, value) || !std::isfinite(value)) {
                return reject(p, Fault::number);
            }
            values.push_back(value);
        }
        auto g = data.grammar;
        auto n = values.size();
        if (g.scored) {
            if (!n) {
                return reject(p, Fault::columns);
            }
            --n;
        }
        auto start = boxes(g) ? 4u : 0u;
        auto stride = g.task == Task::pose ? g.dimensions : 2u;
        if (n < start || (n - start) % stride) {
            return reject(p, Fault::columns);
        }
        size_t count = (n - start) / stride;
        if ((g.task == Task::segment && count < 3) || (g.task == Task::obb && count != 4) ||
            (g.task == Task::pose && count != g.joints) || (g.task == Task::detect && count)) {
            return reject(p, Fault::columns);
        }
        limit(count > limits.vertices || count > limits.points);
        if (!strict &&
            (data.rows.size() == capacity || count > limits.points - data.points.size())) {
            flush();
        }
        limit(count > limits.points - data.points.size());
        data.rows.push_back({category, data.points.size(), count, p});
        if (boxes(g)) {
            data.boxes.push_back({values[0], values[1], values[2], values[3]});
        }
        for (size_t j = start; j < n; j += stride) {
            data.points.push_back({values[j], values[j + 1]});
            if (stride == 3) {
                data.third.push_back(values[j + 2]);
            }
        }
        if (g.scored) {
            data.scores.push_back(values.back());
        }
        ++report.accepted;
    }

    void consume(io::Reader input) {
        grammar(data.grammar, limits);
        limit(input.remaining() > limits.bytes);
        report.bytes = input.remaining();
        std::array<std::byte, 32768> block;
        std::string partial;
        uint64_t line_no = 1, offset = 0;
        while (input.remaining()) {
            auto size = input.read(block, limits.stop);
            std::string_view chunk(reinterpret_cast<const char *>(block.data()), size);
            while (!chunk.empty()) {
                auto n = chunk.find('\n');
                auto part = chunk.substr(0, n);
                limit(part.size() > limits.line - partial.size());
                if (n == chunk.npos) {
                    partial.append(part);
                    break;
                }
                if (!partial.empty()) {
                    partial.append(part);
                    part = partial;
                }
                line(part, {line_no++, offset, part.size()});
                offset += part.size() + 1;
                partial.clear();
                chunk.remove_prefix(n + 1);
            }
        }
        if (!partial.empty()) {
            line(partial, {line_no, offset, partial.size()});
        }
        if (!strict) {
            flush();
        }
        poll(limits);
    }
};

} // namespace

Report scan(io::Reader input, Grammar grammar, size_t capacity, const Receive &receive,
            const Limits &limits) {
    if (!capacity) {
        throw std::invalid_argument("Expected nonzero batch size");
    }
    Parser parser{{grammar}, limits, capacity, receive, false};
    parser.consume(input);
    return std::move(parser.report);
}

Batch read(io::Reader input, Grammar grammar, const Limits &limits) {
    const Receive sink{};
    Parser parser{{grammar}, limits, limits.rows, sink, true};
    parser.consume(input);
    return std::move(parser.data);
}

} // namespace didpix::fmt::yolo_txt
