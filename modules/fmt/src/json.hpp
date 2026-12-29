#pragma once

/// Private bounded JSON documents. Check duplicate keys and nesting while
/// parsing, before handing object members to any dataset adapter.
#include <rapidjson/document.h>
#include <rapidjson/reader.h>
#include <rapidjson/memorystream.h>
#include <rapidjson/writer.h>
#include <rapidjson/stringbuffer.h>
#include <algorithm>
#include <set>
#include <vector>
#include <string_view>
#include <string>
#include <stdexcept>
#include <stop_token>
#include <system_error>

namespace didpix::fmt::json {

namespace rj = rapidjson;
using Value = rj::Value;
using Doc = rj::Document;

struct Limits {
    size_t bytes, depth, values, field;
    std::stop_token stop;
};

inline void limit(bool hit) {
    if (hit) {
        throw std::length_error("JSON resource limit");
    }
}

struct Guard {
    Doc &target;
    Limits limits;
    std::vector<std::set<std::string, std::less<>>> keys = {};
    size_t count = 0;

    void charge() {
        limit(count >= limits.values);
        if (!(count++ % 1024) && limits.stop.stop_requested()) {
            throw std::system_error(std::make_error_code(std::errc::operation_canceled));
        }
    }

    void enter() {
        charge();
        limit(keys.size() >= std::min<size_t>(128, limits.depth));
        keys.emplace_back();
    }

    bool StartObject() {
        enter();
        return target.StartObject();
    }

    bool StartArray() {
        enter();
        return target.StartArray();
    }

    bool EndObject(unsigned n) {
        keys.pop_back();
        return target.EndObject(n);
    }

    bool EndArray(unsigned n) {
        keys.pop_back();
        return target.EndArray(n);
    }

    bool Key(const char *s, unsigned n, bool copy) {
        limit(n > limits.field);
        if (!keys.back().emplace(s, n).second) {
            throw std::invalid_argument("Duplicate JSON member");
        }
        return target.Key(s, n, copy);
    }

    bool String(const char *s, unsigned n, bool copy) {
        charge();
        limit(n > limits.field);
        return target.String(s, n, copy);
    }

    bool RawNumber(const char *, unsigned, bool) { return false; }

    bool Int(int n) {
        charge();
        return target.Int(n);
    }

    bool Int64(int64_t n) {
        charge();
        return target.Int64(n);
    }

    bool Uint(unsigned n) {
        charge();
        return target.Uint(n);
    }

    bool Uint64(uint64_t n) {
        charge();
        return target.Uint64(n);
    }

    bool Double(double n) {
        charge();
        return target.Double(n);
    }

    bool Bool(bool v) {
        charge();
        return target.Bool(v);
    }

    bool Null() {
        charge();
        return target.Null();
    }
};

inline Doc parse(std::string_view text, Limits limits) {
    limit(text.size() > limits.bytes);
    if (text.empty() || text.find('\0') != text.npos) {
        throw std::invalid_argument("Invalid JSON source");
    }
    Doc doc;
    auto build = [&](Doc &out) {
        rj::MemoryStream input(text.data(), text.size());
        Guard guard{out, limits};
        rj::Reader parser;
        auto status = parser.Parse<rj::kParseValidateEncodingFlag | rj::kParseFullPrecisionFlag>(
            input, guard);
        if (!status) {
            throw std::invalid_argument("Invalid JSON at byte " + std::to_string(status.Offset()));
        }
        return true;
    };
    doc.Populate(build);
    return doc;
}

inline std::string dump(const Value &value) {
    rj::StringBuffer buffer;
    rj::Writer<rj::StringBuffer, rj::UTF8<>, rj::UTF8<>, rj::CrtAllocator,
               rj::kWriteValidateEncodingFlag>
        writer(buffer);
    if (!value.Accept(writer)) {
        throw std::invalid_argument("Invalid JSON value");
    }
    return {buffer.GetString(), buffer.GetSize()};
}

inline std::string_view text(const Value &v) {
    if (!v.IsString()) {
        throw std::invalid_argument("Expected JSON string");
    }
    return {v.GetString(), v.GetStringLength()};
}

} // namespace didpix::fmt::json
