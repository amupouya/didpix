#include "tf.hpp"
#include <google/protobuf/io/coded_stream.h>
#include <google/protobuf/wire_format_lite.h>
#include <bit>
#include <climits>
#include <cstring>

namespace didpix::fmt::tf {

namespace {

using namespace detail;
using Input = google::protobuf::io::CodedInputStream;
using Output = google::protobuf::io::CodedOutputStream;
using Wire = google::protobuf::internal::WireFormatLite;

void require(bool ok) {
    if (!ok) {
        throw Invalid("protobuf wire field");
    }
}

struct Budget {
    const Limits &limits;
    size_t keys = 0, features = 0, values = 0;

    void key(std::string_view s) {
        poll(limits);
        limit(keys++ >= limits.keys || s.size() > limits.key_bytes || s.size() > INT_MAX);
        if (s.empty() || !Wire::VerifyUtf8String(s.data(), int(s.size()), Wire::PARSE, "key")) {
            throw Invalid("feature name");
        }
    }

    void feature() {
        poll(limits);
        limit(features++ >= limits.features);
    }

    void value(size_t n = 1) {
        limit(n > limits.values - values);
        values += n;
        if (!(values % 4096)) {
            poll(limits);
        }
    }
};

/// Use the protobuf runtime for lengths, varints and fixed-width words. Read
/// each map entry before insertion so duplicate keys cannot overwrite data.
/// All child lengths are checked against the immediate parent before use.
struct Cursor {
    record::Bytes bytes;
    Input in;

    explicit Cursor(record::Bytes data)
        : bytes(data), in(data.empty() ? reinterpret_cast<const uint8_t *>("")
                                       : reinterpret_cast<const uint8_t *>(data.data()),
                          int(data.size())) {}

    bool more() const { return size_t(in.CurrentPosition()) < bytes.size(); }

    uint32_t tag() {
        auto value = in.ReadTag();
        require(value != 0);
        return value;
    }

    record::Bytes part() {
        int n = 0;
        require(in.ReadVarintSizeAsInt(&n) && n >= 0);
        auto at = size_t(in.CurrentPosition());
        require(size_t(n) <= bytes.size() - at && in.Skip(n));
        return bytes.subspan(at, size_t(n));
    }

    std::string text(size_t maximum) {
        auto v = part();
        limit(v.size() > maximum);
        return std::string(reinterpret_cast<const char *>(v.data()), v.size());
    }

    float real() {
        uint32_t n = 0;
        require(in.ReadLittleEndian32(&n));
        return std::bit_cast<float>(n);
    }

    int64_t integer() {
        uint64_t n = 0;
        require(in.ReadVarint64(&n));
        return std::bit_cast<int64_t>(n);
    }
};

Values feature(record::Bytes data, Budget &budget) {
    budget.feature();
    Cursor f(data);
    if (!f.more()) {
        return {};
    }
    auto type = f.tag();
    require(type == 10 || type == 18 || type == 26);
    Cursor list(f.part());
    require(!f.more());
    Values result;
    if (type == 10) {
        result.emplace<Bytes>();
    }
    if (type == 18) {
        result.emplace<Floats>();
    }
    if (type == 26) {
        result.emplace<Integers>();
    }
    while (list.more()) {
        auto tag = list.tag();
        if (type == 10) {
            require(tag == 10);
            budget.value();
            std::get<Bytes>(result).push_back(list.text(INT_MAX));
        } else if (tag == 10) {
            Cursor packed(list.part());
            if (type == 18) {
                require(packed.bytes.size() % 4 == 0);
                limit(packed.bytes.size() / 4 > budget.limits.values - budget.values);
            }
            while (packed.more()) {
                budget.value();
                if (type == 18) {
                    std::get<Floats>(result).push_back(packed.real());
                } else {
                    std::get<Integers>(result).push_back(packed.integer());
                }
            }
        } else {
            // The protobuf specification also accepts unpacked numeric fields.
            budget.value();
            if (type == 18 && tag == 13) {
                std::get<Floats>(result).push_back(list.real());
            } else if (type == 26 && tag == 8) {
                std::get<Integers>(result).push_back(list.integer());
            } else {
                throw Invalid("feature value type");
            }
        }
    }
    return result;
}

void entries(record::Bytes data, bool temporal, Example &result, Budget &budget) {
    Cursor map(data);
    while (map.more()) {
        require(map.tag() == 10);
        Cursor entry(map.part());
        std::optional<std::string> name;
        std::optional<record::Bytes> value;
        while (entry.more()) {
            auto field = entry.tag();
            if (field == 10 && !name) {
                name = entry.text(budget.limits.key_bytes);
            } else if (field == 18 && !value) {
                value = entry.part();
            } else {
                throw Invalid("map entry");
            }
        }
        require(name.has_value());
        budget.key(*name);
        auto bytes = value.value_or(record::Bytes{});
        if (temporal) {
            auto [it, ok] = result.lists.try_emplace(std::move(*name));
            if (!ok) {
                throw Invalid("repeated feature list");
            }
            Cursor list(bytes);
            while (list.more()) {
                require(list.tag() == 10);
                it->second.push_back(feature(list.part(), budget));
            }
        } else {
            auto [it, ok] = result.context.try_emplace(std::move(*name));
            if (!ok) {
                throw Invalid("repeated context feature");
            }
            it->second = feature(bytes, budget);
        }
    }
}

/// First measure nested lengths, then emit directly into one payload. No
/// intermediate copy of encoded images is needed for length prefixes.
struct Encoder {
    Budget budget;
    std::vector<uint32_t> lengths = {};
    size_t position = 0, next = 0;
    uint8_t *out = nullptr;

    void advance(size_t n) {
        limit(n > std::min<uint64_t>(INT_MAX, budget.limits.shard.payload) - position);
        position += n;
    }

    void varint(uint64_t n) {
        if (out) {
            out = Output::WriteVarint64ToArray(n, out);
        } else {
            advance(Output::VarintSize64(n));
        }
    }

    void text(std::string_view s) {
        varint(10);
        varint(s.size());
        if (out) {
            if (!s.empty()) {
                std::memcpy(out, s.data(), s.size());
            }
            out += s.size();
        } else {
            advance(s.size());
        }
    }

    template <class Body>
    void message(uint32_t tag, Body body) {
        varint(tag);
        if (out) {
            varint(lengths[next++]);
            body();
            return;
        }
        auto index = lengths.size();
        lengths.push_back(0);
        auto start = position;
        body();
        lengths[index] = uint32_t(position - start);
        varint(lengths[index]);
    }

    void put(const Values &v) {
        budget.feature();
        if (v.index() == 0) {
            return;
        }
        message(uint32_t(v.index() * 8 + 2), [&] {
            if (auto bytes = std::get_if<Bytes>(&v)) {
                for (auto &s : *bytes) {
                    budget.value();
                    text(s);
                }
            } else {
                message(10, [&] {
                    if (auto floats = std::get_if<Floats>(&v)) {
                        for (float n : *floats) {
                            budget.value();
                            if (out) {
                                out = Output::WriteLittleEndian32ToArray(std::bit_cast<uint32_t>(n),
                                                                         out);
                            } else {
                                advance(4);
                            }
                        }
                    } else {
                        for (auto n : std::get<Integers>(v)) {
                            budget.value();
                            varint(uint64_t(n));
                        }
                    }
                });
            }
        });
    }

    void write(const Example &row) {
        message(10, [&] {
            for (auto &[key, v] : row.context) {
                budget.key(key);
                message(10, [&] {
                    text(key);
                    message(18, [&] { put(v); });
                });
            }
        });
        if (row.kind == Kind::sequence) {
            message(18, [&] {
                for (auto &[key, steps] : row.lists) {
                    budget.key(key);
                    message(10, [&] {
                        text(key);
                        message(18, [&] {
                            for (auto &v : steps) {
                                message(10, [&] { put(v); });
                            }
                        });
                    });
                }
            });
        }
    }
};

} // namespace

Example read(record::Bytes payload, Kind k, const Limits &limits) {
    kind(k);
    poll(limits);
    limit(payload.size() > limits.shard.payload || payload.size() > INT_MAX);
    Example row{k};
    Budget budget{limits};
    Cursor root(payload);
    while (root.more()) {
        auto tag = root.tag();
        require(tag == 10 || (tag == 18 && k == Kind::sequence));
        entries(root.part(), tag == 18, row, budget);
    }
    return row;
}

std::string encode(const Example &row, const Limits &limits) {
    kind(row.kind);
    poll(limits);
    if (row.kind == Kind::example && !row.lists.empty()) {
        throw Invalid("temporal list in Example");
    }
    Encoder e{{limits}};
    e.write(row);
    std::string bytes(e.position, '\0');
    e.out = reinterpret_cast<uint8_t *>(bytes.data());
    e.budget.keys = e.budget.features = e.budget.values = 0;
    e.write(row);
    return bytes;
}

} // namespace didpix::fmt::tf
