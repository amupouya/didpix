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

// Feature vectors are borrowed from one example or sequence step. Their
// lengths must agree with the class vector before the frame can be used.
struct FrameFields {
    const Slots &slots;
    size_t step;
    const Limits &limits;

    const Values *value(Role role) const { return slots[size_t(role)]; }

    std::optional<std::string_view> text(Role role) const {
        if (!value(role)) {
            return {};
        }
        auto &values = std::get<Bytes>(*value(role));
        if (values.size() != 1 || values.front().empty()) {
            throw Invalid("image bytes, locator or dtype", step);
        }
        return values.front();
    }

    std::optional<int64_t> scalar(Role role) const {
        if (!value(role)) {
            return {};
        }
        auto &values = std::get<Integers>(*value(role));
        if (values.size() != 1 || (role != Role::time && values[0] <= 0)) {
            throw Invalid("dimension or tick", step);
        }
        return values[0];
    }

    const Floats &floats(Role role, size_t count) const {
        if (!value(role)) {
            throw Invalid("missing coordinate vector", step);
        }
        auto &values = std::get<Floats>(*value(role));
        if (values.size() != count) {
            throw Invalid("parallel coordinates", step);
        }
        return values;
    }

    void image(Frame &frame) const {
        frame.encoded = text(Role::encoded);
        frame.locator = text(Role::locator);
        frame.dtype = text(Role::dtype);
        if (!frame.encoded && !frame.locator) {
            throw Invalid("missing image", step);
        }
        if (frame.locator) {
            try {
                (void)relative_path(*frame.locator);
            } catch (const std::invalid_argument &) {
                throw Invalid("image locator", step);
            }
        }
        frame.width = scalar(Role::width);
        frame.height = scalar(Role::height);
        frame.channels = scalar(Role::channels);
        frame.time = scalar(Role::time);
        if (frame.width.has_value() != frame.height.has_value()) {
            throw Invalid("incomplete image shape", step);
        }
    }

    void boxes(Frame &frame, size_t objects) const {
        auto &left = floats(Role::xmin, objects);
        auto &right = floats(Role::xmax, objects);
        auto &top = floats(Role::ymin, objects);
        auto &bottom = floats(Role::ymax, objects);
        frame.boxes.reserve(objects);
        for (size_t i = 0; i < objects; ++i) {
            if (!(i % 2048)) {
                poll(limits);
            }
            geo::XYXY rect{left[i], top[i], right[i], bottom[i]};
            if (!unit(left[i]) || !unit(right[i]) || !unit(top[i]) || !unit(bottom[i]) ||
                geo::validate(rect).issue != geo::BoxIssue::none) {
                throw Invalid("normalized rectangle", step);
            }
            frame.boxes.push_back(rect);
        }
    }

    void masks(Frame &frame, size_t objects) const {
        if (!value(Role::mask)) {
            throw Invalid("missing masks", step);
        }
        frame.masks = std::get<Bytes>(*value(Role::mask));
        if (frame.masks.size() != objects ||
            std::ranges::any_of(frame.masks, [](auto &v) { return v.empty(); })) {
            throw Invalid("instance masks", step);
        }
    }

    void landmarks(Frame &frame, size_t count) const {
        auto &x = floats(Role::x, count);
        auto &y = floats(Role::y, count);
        if (value(Role::visibility)) {
            frame.visibility = std::get<Integers>(*value(Role::visibility));
            if (frame.visibility.size() != count) {
                throw Invalid("landmark visibility length", step);
            }
        }
        frame.points.reserve(count);
        for (size_t i = 0; i < count; ++i) {
            if (!(i % 2048)) {
                poll(limits);
            }
            if (!unit(x[i]) || !unit(y[i]) ||
                (!frame.visibility.empty() &&
                 (frame.visibility[i] < 0 || frame.visibility[i] > 2))) {
                throw Invalid("landmark", step);
            }
            frame.points.push_back({x[i], y[i]});
        }
    }
};

void assign(Frame &frame, const Slots &slots, const Schema &schema, size_t step,
            const Limits &limits, size_t &used) {
    const FrameFields fields{slots, step, limits};
    fields.image(frame);
    if (!fields.value(Role::classes)) {
        throw Invalid("missing class vector", step);
    }
    frame.classes = std::get<Integers>(*fields.value(Role::classes));
    size_t objects = frame.classes.size();
    limit(objects > limits.values - used);
    used += objects;
    if (schema.task == Task::classification) {
        return;
    }
    fields.boxes(frame, objects);
    if (schema.task == Task::masks) {
        fields.masks(frame, objects);
    } else if (schema.task == Task::keypoints) {
        // Check the remaining budget before multiplying two input counts.
        limit(objects > (limits.values - used) / schema.landmarks);
        const auto count = objects * schema.landmarks;
        used += count;
        fields.landmarks(frame, count);
    }
}

} // namespace

// Validate the field mapping before reading individual rows so a schema error cannot depend on
// which feature happens to appear first.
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

Profile profile(const Schema &schema) {
    validate(schema);
    static constexpr auto tasks = std::array{"classification", "detection", "masks", "keypoints"};
    Profile result{{"tensorflow", schema.version,
                    schema.kind == Kind::example ? "Example" : "SequenceExample", schema.name,
                    tasks[size_t(schema.task)]},
                   "normalized",
                   "x right, y down, corners in [0,1]"};
    for (auto &op : result.operations) {
        op = {Status::partial,
              "Explicit feature mappings and label-map revision. Image and mask bytes stay opaque.",
              "TensorFlow v2.19.0, tests/tf.cpp",
              {},
              {}};
        for (auto &f : schema.fields) {
            auto label = (f.temporal ? "feature_lists/" : "context/") + f.name;
            op.fields.push_back(label);
            if (f.required) {
                op.required.push_back(label);
            }
        }
    }
    return result;
}

std::vector<Frame> bind(const Example &row, const Schema &schema, const Limits &limits) {
    poll(limits);
    validate(schema);
    if (row.kind != schema.kind || (row.kind == Kind::example && !row.lists.empty())) {
        throw Invalid("schema kind");
    }
    limit(row.context.size() > limits.keys || row.lists.size() > limits.keys - row.context.size());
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
    limit(n > limits.features);
    std::vector<Frame> frames(n);
    for (size_t i = 0; i < n; ++i) {
        poll(limits);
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
        assign(frames[i], slots, schema, i, limits, used);
        if (i && frames[i].time <= frames[i - 1].time) {
            throw Invalid("non-increasing timestamps", i);
        }
    }
    return frames;
}

std::vector<geo::XYXY> pixels(const Frame &frame) {
    if (!frame.width || !frame.height || *frame.width <= 0 || *frame.height <= 0) {
        throw Invalid("pixel extent");
    }
    std::vector<geo::XYXY> out(frame.boxes.size());
    geo::denormalize(frame.boxes, {double(*frame.width), double(*frame.height)}, out);
    return out;
}

} // namespace didpix::fmt::tf
