#pragma once

/// Private libcsv bridge. Input fields borrow no bytes from the I/O buffer.
/// The callback sees reusable cell storage valid only until it returns.
#include <didpix/io/reader.hpp>
#include <didpix/io/stream.hpp>
#include <csv.h>
#include <algorithm>
#include <exception>
#include <string>
#include <system_error>
#include <vector>

namespace didpix::fmt::delimited {

using Row = std::span<const std::string>;

inline void poll(std::stop_token stop) {
    if (stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("Delimited table resource limit");
    }
}

struct Dialect {
    char delimiter = ',', quote = '"';
};

inline void validate(Dialect d) {
    if (d.delimiter == d.quote || !d.delimiter || !d.quote || d.delimiter == '\r' ||
        d.delimiter == '\n' || d.quote == '\n' || d.quote == '\r') {
        throw std::invalid_argument("Invalid field delimiter or quote");
    }
}

struct Parser {
    csv_parser parser{};

    Parser(Dialect d) {
        validate(d);
        if (csv_init(&parser, CSV_STRICT | CSV_STRICT_FINI)) {
            throw std::bad_alloc();
        }
        csv_set_space_func(&parser, [](unsigned char) { return 0; });
        csv_set_delim(&parser, d.delimiter);
        csv_set_quote(&parser, d.quote);
        csv_set_blk_size(&parser, 4096);
    }

    ~Parser() { csv_free(&parser); }

    Parser(const Parser &) = delete;
};

template <class Limits, class Receive>
void scan(io::Reader input, const Limits &limits, Dialect dialect, Receive receive) {
    poll(limits.stop);
    limit(input.remaining() > limits.bytes);
    if (!limits.chunk) {
        throw std::invalid_argument("Empty table chunk");
    }
    Parser parser(dialect);

    struct Cursor {
        const Limits &limits;
        Receive &callback;
        std::vector<std::string> cells = {};
        size_t used = 0;
        std::exception_ptr error = {};

        static void field(void *data, size_t n, void *context) noexcept {
            auto &c = *static_cast<Cursor *>(context);
            if (c.error) {
                return;
            }
            try {
                limit(n > c.limits.field || c.used >= c.limits.columns);
                if (c.used == c.cells.size()) {
                    c.cells.emplace_back();
                }
                auto &s = c.cells[c.used++];
                s.assign(static_cast<const char *>(data), n);
                if (s.find('\0') != s.npos) {
                    throw std::invalid_argument("NUL in table field");
                }
            } catch (...) {
                c.error = std::current_exception();
            }
        }

        static void row(int, void *context) noexcept {
            auto &c = *static_cast<Cursor *>(context);
            if (c.error) {
                return;
            }
            try {
                poll(c.limits.stop);
                c.callback(Row(c.cells.data(), c.used));
                c.used = 0;
            } catch (...) {
                c.error = std::current_exception();
            }
        }
    } cursor{limits, receive};

    auto p = &parser.parser;
    auto check = [&](bool ok) {
        if (cursor.error) {
            std::rethrow_exception(cursor.error);
        }
        if (!ok) {
            throw std::invalid_argument(csv_strerror(csv_error(p)));
        }
        // A field crossing buffer boundaries can overshoot by at most one chunk
        // and the pending closing quote before it is charged.
        limit(p->entry_pos > limits.field && p->entry_pos - limits.field > 1);
        poll(limits.stop);
    };
    std::vector<std::byte> chunk(std::min<size_t>(limits.chunk, 65536));
    while (input.remaining()) {
        auto n = input.read(chunk, limits.stop);
        check(csv_parse(p, chunk.data(), n, Cursor::field, Cursor::row, &cursor) == n);
    }
    check(csv_fini(p, Cursor::field, Cursor::row, &cursor) == 0);
}

/// Coalesce small fields into transport chunks. Never call a sink on unwind.
template <class Limits>
class Output {
    const Limits &limits;
    Dialect dialect;
    const io::Sink &sink;
    uint64_t *accepted;
    std::string buffer, scratch;
    uint64_t bytes = 0;

    void flush() {
        poll(limits.stop);
        if (sink && !buffer.empty()) {
            sink(std::as_bytes(std::span(buffer)));
        }
        bytes += buffer.size();
        buffer.clear();
        if (accepted) {
            *accepted = bytes;
        }
    }

    void add(std::string_view s) {
        limit(s.size() > limits.bytes - bytes - buffer.size());
        while (!s.empty()) {
            auto n = std::min(s.size(), limits.chunk - buffer.size());
            buffer.append(s.substr(0, n));
            s.remove_prefix(n);
            if (buffer.size() == limits.chunk) {
                flush();
            }
        }
    }

public:
    Output(const Limits &bounds, Dialect d, const io::Sink &sink, uint64_t *prefix)
        : limits(bounds), dialect(d), sink(sink), accepted(prefix) {
        validate(d);
        if (!limits.chunk) {
            throw std::invalid_argument("Empty output chunk");
        }
        poll(limits.stop);
    }

    void row(Row cells) {
        poll(limits.stop);
        limit(cells.size() > limits.columns);
        bool first = true;
        for (auto &field : cells) {
            limit(field.size() > limits.field || field.size() > (SIZE_MAX - 2) / 2);
            if (field.find('\0') != field.npos) {
                throw std::invalid_argument("NUL in table field");
            }
            if (!first) {
                add({&dialect.delimiter, 1});
            }
            first = false;
            const char special[] = {dialect.delimiter, dialect.quote, '\r', '\n'};
            if (!field.empty() && field.find_first_of(special, 0, 4) == field.npos) {
                add(field);
            } else {
                scratch.resize(2 * field.size() + 2);
                auto n = csv_write2(scratch.data(), scratch.size(), field.data(), field.size(),
                                    dialect.quote);
                add(std::string_view(scratch).substr(0, n));
            }
        }
        add("\n");
    }

    uint64_t finish() {
        flush();
        return bytes;
    }
};

} // namespace didpix::fmt::delimited
