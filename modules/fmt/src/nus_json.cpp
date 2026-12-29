#include "nus.hpp"
#include "json.hpp"
#include <algorithm>
#include <cmath>

namespace didpix::fmt::nus {

namespace {

using namespace detail;
using J = json::Value;

struct Reader {
    Kind kind;
    const J &row;
    std::string token;

    [[noreturn]] void fail(const char *key) const { throw Invalid(kind, token, key); }

    const J &get(const char *k) const {
        auto it = row.FindMember(k);
        if (it == row.MemberEnd()) {
            fail(k);
        }
        return it->value;
    }

    std::string str(const char *k, bool empty = false) const {
        auto &v = get(k);
        if (!v.IsString() || (!empty && !v.GetStringLength())) {
            fail(k);
        }
        return std::string(json::text(v));
    }

    Strings strings(const char *k) const {
        auto &a = get(k);
        if (!a.IsArray()) {
            fail(k);
        }
        Strings out;
        out.reserve(a.Size());
        for (auto &v : a.GetArray()) {
            if (!v.IsString() || !v.GetStringLength()) {
                fail(k);
            }
            out.emplace_back(json::text(v));
        }
        return out;
    }

    uint64_t count(const char *k) const {
        auto &v = get(k);
        if (!v.IsUint64()) {
            fail(k);
        }
        return v.GetUint64();
    }

    int64_t tick() const {
        auto &v = get("timestamp");
        if (!v.IsInt64()) {
            fail("timestamp");
        }
        return v.GetInt64();
    }

    std::string path() const {
        auto file = str("filename");
        try {
            (void)relative_path(file);
        } catch (const std::invalid_argument &) {
            fail("filename");
        }
        return file;
    }

    template <size_t N>
    std::array<double, N> numbers(const J &v, const char *key) const {
        if (!v.IsArray() || v.Size() != N) {
            fail(key);
        }
        std::array<double, N> out;
        for (unsigned i = 0; i < N; ++i) {
            if (!v[i].IsNumber() || !std::isfinite(v[i].GetDouble())) {
                fail(key);
            }
            out[i] = v[i].GetDouble();
        }
        return out;
    }

    Rigid pose() const {
        auto [x, y, z] = numbers<3>(get("translation"), "translation");
        auto [w, a, b, c] = numbers<4>(get("rotation"), "rotation");
        if (std::abs(w * w + a * a + b * b + c * c - 1) > 1e-5) {
            fail("rotation norm");
        }
        return {{x, y, z}, geo::Rotation(w, a, b, c)};
    }

    Chain chain() const { return {str("prev", true), str("next", true)}; }

    Payload decode() const {
        switch (kind) {
        case Kind::scene:
            return Scene{str("name"), str("log_token"), str("first_sample_token"),
                         str("last_sample_token"), count("nbr_samples")};
        case Kind::sample:
            return Sample{str("scene_token"), tick(), chain()};
        case Kind::sensor: {
            auto modality = str("modality");
            if (modality != "lidar" && modality != "camera" && modality != "radar") {
                fail("modality");
            }
            return Sensor{str("channel"), std::move(modality)};
        }
        case Kind::sample_data: {
            auto &flag = get("is_key_frame");
            if (!flag.IsBool()) {
                fail("is_key_frame");
            }
            return Data{str("sample_token"),   str("calibrated_sensor_token"),
                        str("ego_pose_token"), path(),
                        str("fileformat"),     count("width"),
                        count("height"),       tick(),
                        flag.GetBool(),        chain()};
        }
        case Kind::calibrated_sensor: {
            Calibration c{str("sensor_token"), pose(), {}};
            auto &m = get("camera_intrinsic");
            if (!m.IsArray() || (m.Size() != 0 && m.Size() != 3)) {
                fail("camera_intrinsic");
            }
            if (m.Size()) {
                auto &out = c.intrinsic.emplace();
                for (unsigned i = 0; i < 3; ++i) {
                    auto r = numbers<3>(m[i], "camera_intrinsic");
                    std::copy(r.begin(), r.end(), out.begin() + 3 * i);
                }
            }
            return c;
        }
        case Kind::ego_pose:
            return Ego{tick(), pose()};
        case Kind::instance:
            return Instance{str("category_token"), str("first_annotation_token"),
                            str("last_annotation_token"), count("nbr_annotations")};
        case Kind::category: {
            Category c{str("name"), {}};
            if (row.HasMember("index")) {
                auto n = count("index");
                if (n > UINT32_MAX) {
                    fail("index");
                }
                c.index = uint32_t(n);
            }
            return c;
        }
        case Kind::sample_annotation: {
            auto [w, length, h] = numbers<3>(get("size"), "size");
            if (w <= 0 || length <= 0 || h <= 0) {
                fail("size");
            }
            auto [t, r] = pose();
            return Annotation{str("sample_token"),
                              str("instance_token"),
                              str("visibility_token", true),
                              strings("attribute_tokens"),
                              {{t.x, t.y, t.z}, {length, w, h}, r},
                              count("num_lidar_pts"),
                              count("num_radar_pts"),
                              chain()};
        }
        case Kind::attribute:
            return Named{str("name")};
        case Kind::visibility:
            return Named{str("level")};
        case Kind::log:
            return Named{str("location")};
        case Kind::map:
            return Map{strings("log_tokens"), path()};
        case Kind::lidarseg:
        case Kind::panoptic:
            return PointFile{str("sample_data_token"), path()};
        }
        fail("kind");
    }
};

/// Parse one object at a time and retain the original slice, preserving
/// decimal spelling, extension fields and exact 64-bit values on export.
std::vector<Row> parse(Kind kind, Text data, const Limits &limits) {
    limit(data.size() > limits.table || data.size() > limits.bytes);
    std::vector<Row> rows;
    auto skip = [&] {
        data.remove_prefix(std::min(data.size(), data.find_first_not_of(" \n\t\r")));
    };
    auto take = [&](char c) {
        skip();
        if (data.empty() || data.front() != c) {
            throw Invalid(kind, {}, "table array");
        }
        data.remove_prefix(1);
        skip();
    };
    take('[');
    size_t values = limits.values;
    if (!data.starts_with(']')) {
        while (true) {
            poll(limits);
            limit(rows.size() >= limits.rows);
            if (!data.starts_with('{')) {
                throw Invalid(kind, {}, "row");
            }
            json::Doc doc;
            rapidjson::MemoryStream input(data.data(), data.size());
            auto load = [&](json::Doc &out) {
                json::Guard guard{out, {limits.table, 64, values, limits.field, limits.stop}};
                rapidjson::Reader parser;
                if (!parser.Parse<rapidjson::kParseStopWhenDoneFlag |
                                  rapidjson::kParseValidateEncodingFlag |
                                  rapidjson::kParseFullPrecisionFlag>(input, guard)) {
                    throw Invalid(kind, {}, "JSON row");
                }
                values -= guard.count;
                return true;
            };
            doc.Populate(load);
            Reader reader{kind, doc, {}};
            reader.token = reader.str("token");
            auto payload = reader.decode();
            rows.push_back({kind, std::move(reader.token), std::move(payload),
                            std::string(data.substr(0, input.Tell())), rows.size()});
            data.remove_prefix(input.Tell());
            skip();
            if (data.starts_with(']')) {
                break;
            }
            take(',');
        }
    }
    take(']');
    if (!data.empty()) {
        throw Invalid(kind, {}, "trailing content");
    }
    return rows;
}

} // namespace

std::vector<Row> read(Table table, const Limits &limits) {
    poll(limits);
    (void)name(table.kind);
    auto &input = table.source;
    limit(input.remaining() > limits.table || input.remaining() > limits.bytes);
    if (!input.remaining()) {
        throw Invalid(table.kind, {}, "empty file");
    }
    auto view = [&](std::span<const std::byte> bytes) {
        return parse(table.kind, {reinterpret_cast<const char *>(bytes.data()), bytes.size()},
                     limits);
    };
    if (auto bytes = input.borrowed()) {
        return view(*bytes);
    }
    auto data = input.take(input.remaining(), limits.table, limits.stop);
    return view(data);
}

} // namespace didpix::fmt::nus
