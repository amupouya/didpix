#pragma once

#include "coco.hpp"
#include <rapidjson/reader.h>
#include <set>
#include <algorithm>

namespace didpix::fmt::coco::detail {

/// RapidJSON's input concept, with bounded physical reads and lexical limits.
/// Tell is relative to the original cursor, independent of buffered lookahead.
class Stream {
public:
    using Ch = char;

    Stream(io::Reader input, ResourceKey revision, const Limits &bounds)
        : source(revision), limits(bounds), input_(input),
          buffer_(std::min<size_t>(limits.chunk, 65536)) {
        poll(limits);
        if (buffer_.empty()) {
            throw std::invalid_argument("Empty JSON input chunk");
        }
        limit(input.remaining() > limits.bytes || input.remaining() > SIZE_MAX);
    }

    size_t Tell() const { return offset_; }

    char Peek() {
        if (cursor_ == available_) {
            if (!input_.remaining()) {
                return 0;
            }
            available_ = input_.read(buffer_, limits.stop);
            cursor_ = 0;
        }
        auto ch = char(buffer_[cursor_]);
        if (!ch) {
            throw Invalid(Fault::syntax, "NUL", source, offset_);
        }
        return ch;
    }

    // Bound a token even when it crosses several refills. Delimiters inside
    // quoted strings belong to the token, including an escaped quote.
    char Take() {
        auto ch = Peek();
        if (!ch) {
            return 0;
        }
        if (!(offset_ % 4096)) {
            poll(limits);
        }
        ++offset_;
        ++cursor_;
        if (in_string_) {
            if (escaped_) {
                escaped_ = false;
            } else if (ch == '\\') {
                escaped_ = true;
            } else if (ch == '"') {
                in_string_ = false;
            }
        } else if (ch == '"') {
            in_string_ = true;
            start = offset_ - 1;
            in_atom_ = false;
        } else if (ch == ' ' || ch == '\r' || ch == '\t' || ch == '\n' || ch == ',' || ch == ':') {
            in_atom_ = false;
            return ch;
        } else if (ch == '{' || ch == '}' || ch == '[' || ch == ']') {
            in_atom_ = false;
            start = offset_ - 1;
            return ch;
        } else if (!in_atom_) {
            in_atom_ = true;
            start = offset_ - 1;
        }
        limit(offset_ - start > limits.token);
        return ch;
    }

    char *PutBegin() { throw std::logic_error("Read only"); }

    size_t PutEnd(char *) { throw std::logic_error("Read only"); }

    void Put(char) { throw std::logic_error("Read only"); }

    void Flush() {}

    ResourceKey source;
    const Limits &limits;
    size_t start = 0;

private:
    io::Reader input_;
    std::vector<std::byte> buffer_;
    size_t offset_ = 0, cursor_ = 0, available_ = 0;
    bool in_string_ = false, escaped_ = false, in_atom_ = false;
};

/// Persistent storage only for keys in open objects. A duplicate nested
/// field is rejected even when the caller ignores the entire extension.
template <class Visitor>
struct Events : rapidjson::BaseReaderHandler<rapidjson::UTF8<>, Events<Visitor>> {
    struct Frame {
        bool object;
        size_t start;
        std::set<std::string, std::less<>> keys = {};
        std::string_view key = {};
    };

    Stream &in;
    Visitor &visitor;
    std::vector<Frame> stack;
    size_t key_bytes = 0;

    Events(Stream &input, Visitor &sink) : in(input), visitor(sink) {}

    std::string_view key() const { return stack.empty() ? std::string_view{} : stack.back().key; }

    bool Key(const char *p, rapidjson::SizeType n, bool) {
        limit(n > in.limits.record - key_bytes || stack.back().keys.size() >= in.limits.values);
        key_bytes += n;
        auto [field, inserted] = stack.back().keys.emplace(p, n);
        if (!inserted) {
            throw Invalid(Fault::duplicate, *field, in.source, in.start);
        }
        stack.back().key = *field;
        return true;
    }

    bool open(bool object) {
        limit(stack.size() >= std::min<size_t>(128, in.limits.depth));
        visitor.start(stack.size(), key(), object, in.start);
        stack.push_back({object, in.start});
        return true;
    }

    bool close(size_t n) {
        auto start = stack.back().start;
        for (auto &k : stack.back().keys) {
            key_bytes -= k.size();
        }
        stack.pop_back();
        visitor.finish(stack.size(), key(), start, in.Tell(), n);
        return true;
    }

    bool StartObject() { return open(true); }

    bool StartArray() { return open(false); }

    bool EndObject(rapidjson::SizeType n) { return close(n); }

    bool EndArray(rapidjson::SizeType n) { return close(n); }

    bool scalar(std::string_view number = {}) {
        visitor.scalar(stack.size(), key(), in.start, in.Tell(), number);
        return true;
    }

    bool String(const char *, rapidjson::SizeType, bool) { return scalar(); }

    bool Bool(bool) { return scalar(); }

    bool Null() { return scalar(); }

    bool RawNumber(const char *p, rapidjson::SizeType n, bool) { return scalar({p, n}); }
};

template <class Visitor>
void parse(io::Reader input, ResourceKey source, const Limits &limits, Visitor &sink) {
    Stream stream(input, source, limits);
    Events<Visitor> handler(stream, sink);
    rapidjson::Reader parser;
    const auto result =
        parser.Parse<rapidjson::kParseValidateEncodingFlag | rapidjson::kParseNumbersAsStringsFlag>(
            stream, handler);
    if (!result) {
        throw Invalid(Fault::syntax, "json", source, result.Offset());
    }
    poll(limits);
}

} // namespace didpix::fmt::coco::detail
