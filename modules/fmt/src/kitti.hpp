#pragma once

#include <didpix/fmt/kitti.hpp>
#include <charconv>
#include <cmath>
#include <system_error>
#include <set>

namespace didpix::fmt::kitti::detail {

using Text = std::string_view;

inline void limit(bool exceeded) {
    if (exceeded) {
        throw std::length_error("KITTI resource limit");
    }
}

inline void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

// Tokens borrow a single input line. Retain its location when a numeric field fails partway
// through the record.
struct Words {
    Text rest;
    size_t line;

    Text next() {
        auto pos = rest.find_first_not_of(" \t\r");
        if (pos == rest.npos) {
            return {};
        }
        rest.remove_prefix(pos);
        auto s = rest.substr(0, rest.find_first_of(" \t\r"));
        rest.remove_prefix(s.size());
        return s;
    }

    template <class T>
    T number(Text field) {
        auto s = next();
        if (s.empty()) {
            throw Invalid(std::string(field), line);
        }
        T v;
        auto r = std::from_chars(s.data(), s.data() + s.size(), v);
        if (r.ec != std::errc{} || r.ptr != s.data() + s.size() || !std::isfinite(v)) {
            throw Invalid(std::string(field), line);
        }
        return v;
    }
};

using Line = std::function<void(Words)>;
void lines(io::Reader input, const Limits &limits, const Line &receive);

struct Validate {
    File file;
    std::set<std::pair<uint64_t, int64_t>> keys = {};
    void row(const Row &r, size_t line);
};

struct Output {
    const Limits &limits;
    const io::Sink &sink;
    uint64_t *accepted;
    std::string data = {}, line = {};
    uint64_t total = 0;
    void word(Text s);

    template <class T>
    void number(T n) {
        if (!std::isfinite(n)) {
            throw Invalid("nonfinite number");
        }
        char chars[64];
        auto r = std::to_chars(chars, chars + sizeof(chars), n);
        if (r.ec != std::errc{}) {
            throw Invalid("number");
        }
        word(Text(chars, size_t(r.ptr - chars)));
    }

    void end();
    void flush();
};

void labels(const Labels &labels, Output &out);
void matrices(const Calibration &c, Output &out);
void verify(const Calibration &c, unsigned camera);

} // namespace didpix::fmt::kitti::detail
