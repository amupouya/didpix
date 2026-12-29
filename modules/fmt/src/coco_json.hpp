#pragma once
#include "coco.hpp"
#include <rapidjson/reader.h>
#include <set>
#include <charconv>
#include <algorithm>
namespace didpix::fmt::coco::detail {
/// RapidJSON's input concept, with bounded physical reads and lexical limits.
/// Tell is relative to the original cursor, independent of buffered lookahead.
class Stream {
public:
    using Ch = char;
    Stream(io::Reader input, ResourceKey revision, const Limits &limits)
        : source(revision), l(limits), input_(input), buffer_(std::min<size_t>(l.chunk, 65536)) {
        poll(l);
        if (buffer_.empty()) {
            throw std::invalid_argument("Empty JSON input chunk");
        }
        limit(input.remaining() > l.bytes || input.remaining() > SIZE_MAX);
    }
    size_t Tell() const { return pos_; }
    char Peek() {
        if (at_ == available_) {
            if (!input_.remaining()) {
                return 0;
            }
            available_ = input_.read(buffer_, l.stop);
            at_ = 0;
        }
        auto ch = char(buffer_[at_]);
        if (!ch) {
            throw Invalid(Fault::syntax, "NUL", source, pos_);
        }
        return ch;
    }
    char Take() {
        auto ch = Peek();
        if (!ch) {
            return 0;
        }
        if (!(pos_ % 4096)) {
            poll(l);
        }
        ++pos_;
        ++at_;
        if (quoted_) {
            if (escape_) {
                escape_ = false;
            } else if (ch == '\\') {
                escape_ = true;
            } else if (ch == '"') {
                quoted_ = false;
            }
        } else if (ch == '"') {
            quoted_ = true;
            start = pos_ - 1;
            atom_ = false;
        } else if (ch == ' ' || ch == '\r' || ch == '\t' || ch == '\n' || ch == ',' || ch == ':') {
            atom_ = false;
            return ch;
        } else if (ch == '{' || ch == '}' || ch == '[' || ch == ']') {
            atom_ = false;
            start = pos_ - 1;
            return ch;
        } else if (!atom_) {
            atom_ = true;
            start = pos_ - 1;
        }
        limit(pos_ - start > l.token);
        return ch;
    }
    char *PutBegin() { throw std::logic_error("Read only"); }
    size_t PutEnd(char *) { throw std::logic_error("Read only"); }
    void Put(char) { throw std::logic_error("Read only"); }
    void Flush() {}
    ResourceKey source;
    const Limits &l;
    size_t start = 0;

private:
    io::Reader input_;
    std::vector<std::byte> buffer_;
    size_t pos_ = 0, at_ = 0, available_ = 0;
    bool quoted_ = false, escape_ = false, atom_ = false;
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
        limit(n > in.l.record - key_bytes || stack.back().keys.size() >= in.l.values);
        key_bytes += n;
        auto [i, ok] = stack.back().keys.emplace(p, n);
        if (!ok) {
            throw Invalid(Fault::duplicate, *i, in.source, in.start);
        }
        stack.back().key = *i;
        return true;
    }
    bool open(bool object) {
        limit(stack.size() >= std::min<size_t>(128, in.l.depth));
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
void parse(io::Reader input, ResourceKey src, const Limits &l, Visitor &sink) {
    Stream stream(input, src, l);
    Events<Visitor> handler(stream, sink);
    rapidjson::Reader parser;
    auto r =
        parser.Parse<rapidjson::kParseValidateEncodingFlag | rapidjson::kParseNumbersAsStringsFlag>(
            stream, handler);
    if (!r) {
        throw Invalid(Fault::syntax, "json", src, r.Offset());
    }
    poll(l);
}
} // namespace didpix::fmt::coco::detail
