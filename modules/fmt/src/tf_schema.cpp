#include "tf.hpp"
#include <algorithm>
#include <set>
#include <cmath>

namespace didpix::fmt::tf {
namespace {
using namespace detail;
constexpr size_t roles = size_t(Role::time) + 1;
using Slots = std::array<const Values *, roles>;
size_t type(Role r) {
    switch (r) {
    case Role::encoded:
    case Role::locator:
    case Role::mask:
    case Role::dtype:
        return 1;
    case Role::xmin:
    case Role::xmax:
    case Role::ymin:
    case Role::ymax:
    case Role::x:
    case Role::y:
        return 2;
    default:
        return 3;
    }
}
bool unit(float n) {
    return n >= 0 && n <= 1;
}
void assign(Frame &f, const Slots &s, const Schema &schema, size_t step, const Limits &l,
            size_t &used) {
    auto value = [&](Role r) { return s[size_t(r)]; };
    auto text = [&](Role r) -> std::optional<std::string_view> {
        if (!value(r)) {
            return {};
        }
        auto &v = std::get<Bytes>(*value(r));
        if (v.size() != 1 || v.front().empty()) {
            throw Invalid("image bytes, locator or dtype", step);
        }
        return v.front();
    };
    auto scalar = [&](Role r) -> std::optional<int64_t> {
        if (!value(r)) {
            return {};
        }
        auto &v = std::get<Integers>(*value(r));
        if (v.size() != 1 || (r != Role::time && v[0] <= 0)) {
            throw Invalid("dimension or tick", step);
        }
        return v[0];
    };
    auto floats = [&](Role r, size_t count) -> const Floats & {
        if (!value(r)) {
            throw Invalid("missing coordinate vector", step);
        }
        auto &v = std::get<Floats>(*value(r));
        if (v.size() != count) {
            throw Invalid("parallel coordinates", step);
        }
        return v;
    };
    f.encoded = text(Role::encoded);
    f.locator = text(Role::locator);
    f.dtype = text(Role::dtype);
    if (!f.encoded && !f.locator) {
        throw Invalid("missing image", step);
    }
    if (f.locator) {
        try {
            (void)relative_path(*f.locator);
        } catch (const std::invalid_argument &) {
            throw Invalid("image locator", step);
        }
    }
    f.width = scalar(Role::width);
    f.height = scalar(Role::height);
    f.channels = scalar(Role::channels);
    f.time = scalar(Role::time);
    if (f.width.has_value() != f.height.has_value()) {
        throw Invalid("incomplete image shape", step);
    }
    if (!value(Role::classes)) {
        throw Invalid("missing class vector", step);
    }
    f.classes = std::get<Integers>(*value(Role::classes));
    size_t n = f.classes.size();
    limit(n > l.values - used);
    used += n;
    if (schema.task == Task::classification) {
        return;
    }
    auto &left = floats(Role::xmin, n);
    auto &right = floats(Role::xmax, n);
    auto &top = floats(Role::ymin, n);
    auto &bottom = floats(Role::ymax, n);
    f.boxes.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        if (!(i % 2048)) {
            poll(l);
        }
        geo::XYXY rect{left[i], top[i], right[i], bottom[i]};
        if (!unit(left[i]) || !unit(right[i]) || !unit(top[i]) || !unit(bottom[i]) ||
            geo::validate(rect).issue != geo::BoxIssue::none) {
            throw Invalid("normalized rectangle", step);
        }
        f.boxes.push_back(rect);
    }
    if (schema.task == Task::masks) {
        if (!value(Role::mask)) {
            throw Invalid("missing masks", step);
        }
        f.masks = std::get<Bytes>(*value(Role::mask));
        if (f.masks.size() != n ||
            std::ranges::any_of(f.masks, [](auto &v) { return v.empty(); })) {
            throw Invalid("instance masks", step);
        }
    }
    if (schema.task == Task::keypoints) {
        limit(n > (l.values - used) / schema.landmarks);
        auto count = n * schema.landmarks;
        used += count;
        auto &x = floats(Role::x, count);
        auto &y = floats(Role::y, count);
        if (value(Role::visibility)) {
            f.visibility = std::get<Integers>(*value(Role::visibility));
            if (f.visibility.size() != count) {
                throw Invalid("landmark visibility length", step);
            }
        }
        f.points.reserve(count);
        for (size_t i = 0; i < count; ++i) {
            if (!(i % 2048)) {
                poll(l);
            }
            if (!unit(x[i]) || !unit(y[i]) ||
                (!f.visibility.empty() && (f.visibility[i] < 0 || f.visibility[i] > 2))) {
                throw Invalid("landmark", step);
            }
            f.points.push_back({x[i], y[i]});
        }
    }
}
} // namespace
void detail::validate(const Schema &s) {
    kind(s.kind);
    if (s.name.empty() || s.version.empty() || s.task < Task::classification ||
        s.task > Task::keypoints || (s.task == Task::keypoints) != (s.landmarks != 0)) {
        throw Invalid("schema");
    }
    std::array<bool, roles> present{};
    std::set<std::pair<bool, std::string_view>> keys;
    for (auto &f : s.fields) {
        auto r = size_t(f.role);
        if (r >= roles || present[r] || f.name.empty() ||
            !keys.emplace(f.temporal, f.name).second || (f.temporal && s.kind != Kind::sequence) ||
            (f.fallback && (f.required || f.fallback->index() != type(f.role))) ||
            (f.role == Role::time && (!f.temporal || !f.required)) ||
            (f.role == Role::mask && s.task != Task::masks) ||
            (f.role >= Role::x && f.role <= Role::visibility && s.task != Task::keypoints) ||
            (f.role >= Role::xmin && f.role <= Role::ymax && s.task == Task::classification)) {
            throw Invalid("schema mapping");
        }
        present[r] = true;
    }
    auto has = [&](Role r) { return present[size_t(r)]; };
    if ((!has(Role::encoded) && !has(Role::locator)) || !has(Role::classes) ||
        has(Role::width) != has(Role::height) || (s.kind == Kind::sequence && !has(Role::time)) ||
        (s.task != Task::classification &&
         (!has(Role::xmin) || !has(Role::xmax) || !has(Role::ymin) || !has(Role::ymax))) ||
        (s.task == Task::masks && !has(Role::mask)) ||
        (s.task == Task::keypoints && (!has(Role::x) || !has(Role::y)))) {
        throw Invalid("incomplete schema");
    }
}
Schema standard(Kind kind, Task task, data::Version label_map, size_t landmarks) {
    bool seq = kind == Kind::sequence;
    Schema schema{kind,
                  task,
                  "didpix.image",
                  "1",
                  label_map,
                  {{Role::encoded, "image/encoded", seq},
                   {Role::locator, "image/filename", seq},
                   {Role::height, "image/height"},
                   {Role::width, "image/width"},
                   {Role::channels, "image/channels"},
                   {Role::dtype, "image/dtype"},
                   {Role::classes,
                    task == Task::classification ? "image/class/label" : "image/object/class/label",
                    seq, true}},
                  landmarks};
    auto add = [&](Role r, std::string key, bool required = true) {
        schema.fields.push_back({r, std::move(key), seq, required});
    };
    if (task != Task::classification) {
        add(Role::xmin, "image/object/bbox/xmin");
        add(Role::ymin, "image/object/bbox/ymin");
        add(Role::xmax, "image/object/bbox/xmax");
        add(Role::ymax, "image/object/bbox/ymax");
    }
    if (task == Task::masks) {
        add(Role::mask, "image/object/mask");
    }
    if (task == Task::keypoints) {
        add(Role::x, "image/object/keypoint/x");
        add(Role::y, "image/object/keypoint/y");
        add(Role::visibility, "image/object/keypoint/visibility", false);
    }
    if (seq) {
        add(Role::time, "image/timestamp");
    }
    validate(schema);
    return schema;
}
Profile profile(const Schema &s) {
    validate(s);
    static constexpr auto tasks = std::array{"classification", "detection", "masks", "keypoints"};
    Profile p{{"tensorflow", s.version, s.kind == Kind::example ? "Example" : "SequenceExample",
               s.name, tasks[size_t(s.task)]},
              "normalized",
              "x right, y down, corners in [0,1]"};
    for (auto &op : p.operations) {
        op = {Status::partial,
              "Explicit feature mappings and label-map revision. Image and mask bytes stay opaque.",
              "TensorFlow v2.19.0, tests/tf.cpp",
              {},
              {}};
        for (auto &f : s.fields) {
            auto label = (f.temporal ? "feature_lists/" : "context/") + f.name;
            op.fields.push_back(label);
            if (f.required) {
                op.required.push_back(label);
            }
        }
    }
    return p;
}
std::vector<Frame> bind(const Example &row, const Schema &schema, const Limits &l) {
    poll(l);
    validate(schema);
    if (row.kind != schema.kind || (row.kind == Kind::example && !row.lists.empty())) {
        throw Invalid("schema kind");
    }
    limit(row.context.size() > l.keys || row.lists.size() > l.keys - row.context.size());
    std::optional<size_t> count;
    struct Mapping {
        const Field &field;
        const Values *constant;
        const std::vector<Values> *steps;
    };
    std::vector<Mapping> mapped;
    for (auto &f : schema.fields) {
        Mapping m{f, nullptr, nullptr};
        if (f.temporal) {
            auto it = row.lists.find(f.name);
            if (it != row.lists.end()) {
                m.steps = &it->second;
                if (count && *count != m.steps->size()) {
                    throw Invalid("unaligned feature lists");
                }
                count = m.steps->size();
            }
        } else if (auto it = row.context.find(f.name); it != row.context.end()) {
            m.constant = &it->second;
        }
        if (!m.constant && !m.steps && f.required) {
            throw Invalid(f.name);
        }
        mapped.push_back(m);
    }
    size_t n = count.value_or(1), used = 0;
    limit(n > l.features);
    std::vector<Frame> frames(n);
    for (size_t i = 0; i < n; ++i) {
        poll(l);
        Slots slots{};
        for (auto &m : mapped) {
            auto v = m.steps ? &(*m.steps)[i] : m.constant;
            if (!v && m.field.fallback) {
                v = &*m.field.fallback;
                frames[i].defaulted.push_back(m.field.role);
            }
            if (v && v->index() != type(m.field.role)) {
                throw Invalid(m.field.name, i);
            }
            slots[size_t(m.field.role)] = v;
        }
        assign(frames[i], slots, schema, i, l, used);
        if (i && frames[i].time <= frames[i - 1].time) {
            throw Invalid("non-increasing timestamps", i);
        }
    }
    return frames;
}
std::vector<geo::XYXY> pixels(const Frame &f) {
    if (!f.width || !f.height || *f.width <= 0 || *f.height <= 0) {
        throw Invalid("pixel extent");
    }
    std::vector<geo::XYXY> out(f.boxes.size());
    geo::denormalize(f.boxes, {double(*f.width), double(*f.height)}, out);
    return out;
}
} // namespace didpix::fmt::tf
