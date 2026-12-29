#include "coco_json.hpp"
#include <numeric>
namespace didpix::fmt::coco {
namespace {
using namespace detail;
using View = std::string_view;
Table table(View k) {
    if (k == "images") {
        return Table::images;
    }
    if (k == "categories") {
        return Table::categories;
    }
    if (k == "licenses") {
        return Table::licenses;
    }
    if (k == "annotations") {
        return Table::annotations;
    }
    return Table::metadata;
}
template <class T> auto lookup(const std::vector<T> &rows, Id id) {
    auto i = std::ranges::lower_bound(rows, id, {}, &T::id);
    return i != rows.end() && i->id == id ? &*i : nullptr;
}
struct Builder {
    ResourceKey src;
    Task task;
    const Limits &l;
    std::vector<Row> &rows;
    Catalog &catalog;
    std::vector<size_t> &annotations;
    size_t budget;
    Table active = Table::metadata;
    std::array<bool, 4> found{};
    size_t values = 0, extensions = 0;
    Row row{Table::metadata, {0, 0}};
    mask::Shape shape{};
    size_t joints = 0;
    std::vector<std::pair<Id, size_t>> segments = {};
    bool segment_list = false;
    size_t base() const { return results(task) ? 1 : 2; }
    [[noreturn]] void fail(Fault f, View key, size_t at, std::optional<Id> id = {}) const {
        throw Invalid(f, std::string(key), src, at, id);
    }
    void charge(size_t n) {
        limit(n > budget);
        budget -= n;
    }
    void count(size_t start) {
        limit(values >= l.values || start - row.range.offset() > l.record);
        ++values;
    }
    void reserve() {
        limit(rows.size() >= l.rows);
        charge(sizeof(Row) + 2 * sizeof(size_t));
    }
    void metadata(View name, size_t start, size_t end) {
        reserve();
        limit(end - start > l.record || end - start > l.extensions - extensions);
        extensions += end - start;
        charge(name.size());
        Row r{Table::metadata, {start, end - start}};
        r.name = name;
        rows.push_back(std::move(r));
    }
    void start(size_t depth, View name, bool object, size_t at) {
        if (!depth) {
            if (object == results(task)) {
                fail(Fault::task, "root", at);
            }
            if (!object) {
                active = Table::annotations;
            }
            return;
        }
        if (depth == 1 && !results(task)) {
            active = table(name);
            if (active != Table::metadata) {
                if (object) {
                    fail(Fault::type, name, at);
                }
                found[size_t(active)] = true;
            } else {
                row = {Table::metadata, {at, 0}};
                values = 0;
            }
            return;
        }
        if (depth == base() && active != Table::metadata) {
            if (!object) {
                fail(Fault::type, "table row", at);
            }
            reserve();
            row = {active, {at, 0}};
            values = 0;
            shape = {};
            joints = 0;
            segment_list = false;
        }
        count(at);
        if (depth == base() + 1 && active != Table::metadata &&
            (name == "id" || (active == Table::images && name == "license") ||
             (active == Table::annotations && (name == "category_id" || name == "image_id")))) {
            fail(Fault::type, name, at);
        }
        if (depth == base() + 1 && active == Table::annotations && name == "segments_info") {
            if (task != Task::panoptic || object) {
                fail(Fault::task, name, at);
            }
            segment_list = true;
        }
    }
    Id integer(View raw, View key, size_t at) const {
        if (raw.empty()) {
            fail(Fault::type, key, at);
        }
        Id id;
        auto r = std::from_chars(raw.data(), raw.data() + raw.size(), id);
        if (r.ec != std::errc{} || r.ptr != raw.data() + raw.size()) {
            fail(Fault::type, key, at);
        }
        return id;
    }
    void scalar(size_t depth, View key, size_t at, size_t end, View raw) {
        if (!depth) {
            fail(Fault::task, "root", at);
        }
        if (depth == 1 && !results(task)) {
            if (table(key) != Table::metadata) {
                fail(Fault::type, key, at);
            }
            metadata(key, at, end);
            return;
        }
        if (depth == base() && active != Table::metadata) {
            fail(Fault::type, "table row", at);
        }
        count(at);
        if (depth == base() + 3 && segment_list && key == "category_id") {
            limit(segments.size() >= l.rows);
            charge(sizeof(segments.front()));
            segments.emplace_back(integer(raw, key, at), at);
        }
        if (depth != base() + 1 || active == Table::metadata) {
            return;
        }
        if (key == "id") {
            row.id = integer(raw, key, at);
        }
        if (active == Table::images) {
            if (key == "license") {
                row.license = integer(raw, key, at);
            }
            if (key == "width" || key == "height") {
                auto value = integer(raw, key, at);
                if (!value || value > UINT32_MAX) {
                    fail(Fault::range, key, at);
                }
                (key == "width" ? shape.width : shape.height) = uint32_t(value);
            }
        }
        if (active == Table::annotations) {
            if (key == "image_id") {
                row.image = integer(raw, key, at);
            }
            if (key == "category_id") {
                row.category = integer(raw, key, at);
            }
        }
    }
    void finish(size_t depth, View name, size_t start, size_t end, size_t n) {
        if (!depth) {
            return;
        }
        if (depth == 1 && !results(task)) {
            if (active == Table::metadata) {
                metadata(name, start, end);
            }
            active = Table::metadata;
            return;
        }
        if (active == Table::metadata) {
            return;
        }
        if (depth == base() + 1 && active == Table::categories && name == "keypoints") {
            joints = n;
        }
        if (depth == base() + 1 && name == "segments_info") {
            segment_list = false;
        }
        if (depth != base()) {
            return;
        }
        limit(end - start > l.record);
        row.range = {start, end - start};
        if (!row.id &&
            (active != Table::annotations || (!results(task) && task != Task::panoptic))) {
            fail(Fault::missing, "id", start);
        }
        if (active == Table::images) {
            if (!shape.width || !shape.height) {
                fail(Fault::missing, "image dimensions", start, row.id);
            }
            frame(shape, l);
            charge(sizeof(ImageRef));
            catalog.images.push_back({*row.id, shape});
        } else if (active == Table::categories) {
            limit(joints > l.vertices);
            charge(sizeof(CategoryRef));
            catalog.categories.push_back({*row.id, joints});
        } else if (active == Table::annotations) {
            if (!row.image) {
                fail(Fault::missing, "image_id", start, row.id);
            }
            if (!row.category && task != Task::panoptic) {
                fail(Fault::missing, "category_id", start, row.id);
            }
            annotations.push_back(rows.size());
        }
        rows.push_back(std::move(row));
    }
    void resolve() {
        poll(l);
        if (!results(task) && (!found[0] || !found[1] || !found[3])) {
            fail(Fault::missing, "dataset tables", 0);
        }
        std::vector<size_t> by_id;
        by_id.reserve(rows.size());
        for (size_t i = 0; i < rows.size(); ++i) {
            if (rows[i].id) {
                by_id.push_back(i);
            }
        }
        auto key = [&](size_t i) { return std::pair(rows[i].table, *rows[i].id); };
        std::ranges::sort(by_id, {}, key);
        if (auto i = std::ranges::adjacent_find(by_id, {}, key); i != by_id.end()) {
            fail(Fault::duplicate, "id", rows[*i].range.offset(), rows[*i].id);
        }
        auto prepare = [&]<class T>(std::vector<T> &v) {
            std::ranges::sort(v, {}, &T::id);
            if (auto i = std::ranges::adjacent_find(v, {}, &T::id); i != v.end()) {
                fail(Fault::duplicate, "catalog.id", 0, i->id);
            }
        };
        prepare(catalog.images);
        prepare(catalog.categories);
        for (auto &image : catalog.images) {
            frame(image.shape, l);
        }
        for (auto &r : rows) {
            poll(l);
            auto at = r.range.offset();
            if (r.license && !std::ranges::binary_search(
                                 by_id, std::pair(Table::licenses, *r.license), {}, key)) {
                fail(Fault::dangling, "license", at, r.license);
            }
            if (r.image && !lookup(catalog.images, *r.image)) {
                fail(Fault::dangling, "image_id", at, r.image);
            }
            if (r.category && !lookup(catalog.categories, *r.category)) {
                fail(Fault::dangling, "category_id", at, r.category);
            }
        }
        for (auto [id, at] : segments) {
            if (!lookup(catalog.categories, id)) {
                fail(Fault::dangling, "segment.category_id", at, id);
            }
        }
        std::ranges::sort(annotations, {}, [&](size_t i) { return std::pair(*rows[i].image, i); });
        if (task == Task::panoptic) {
            auto i = std::ranges::adjacent_find(annotations, {},
                                                [&](size_t j) { return rows[j].image; });
            if (i != annotations.end()) {
                fail(Fault::duplicate, "panoptic.image_id", rows[*i].range.offset(),
                     rows[*i].image);
            }
        }
        poll(l);
    }
};
} // namespace
Index::Index(io::Reader input, ResourceKey revision, Task task, const Catalog *external,
             const Limits &l)
    : task_(task), revision_(revision), bytes_(input.remaining()), catalog_{revision, {}, {}} {
    if (task < Task::instances || task > Task::poses || results(task) != (external != nullptr)) {
        throw std::invalid_argument("COCO results require an external catalog only");
    }
    poll(l);
    Builder index{revision, task, l, rows_, catalog_, annotations_, l.index};
    if (external) {
        limit(external->images.size() > l.rows || external->categories.size() > l.rows);
        limit(external->images.size() > l.index / sizeof(ImageRef) ||
              external->categories.size() > l.index / sizeof(CategoryRef));
        index.charge(external->images.size() * sizeof(ImageRef));
        index.charge(external->categories.size() * sizeof(CategoryRef));
        catalog_ = *external;
    }
    parse(input, revision, l, index);
    index.resolve();
}
std::span<const size_t> Index::select(Id image) const & {
    auto range = std::ranges::equal_range(annotations_, image, {},
                                          [&](size_t i) { return *rows_[i].image; });
    return {range.begin(), range.end()};
}
const ImageRef &Index::image(Id id) const & {
    auto p = lookup(catalog_.images, id);
    if (!p) {
        throw std::out_of_range("Unknown image");
    }
    return *p;
}
const CategoryRef &Index::category(Id id) const & {
    auto p = lookup(catalog_.categories, id);
    if (!p) {
        throw std::out_of_range("Unknown category");
    }
    return *p;
}

namespace {
struct Probe {
    bool object = false, root = false, images = false, categories = false, annotations = false;
    bool image = false, category = false, score = false, box = false, mask = false, points = false,
         segments = false;
    bool in_annotations = false;
    void see(size_t depth, View name) {
        if (!in_annotations || depth != (object ? 3u : 2u)) {
            return;
        }
        image |= name == "image_id";
        category |= name == "category_id";
        score |= name == "score";
        box |= name == "bbox";
        mask |= name == "segmentation";
        points |= name == "keypoints";
        segments |= name == "segments_info";
    }
    void start(size_t depth, View name, bool obj, size_t) {
        if (!depth) {
            object = obj;
            root = true;
            in_annotations = !obj;
        }
        if (depth == 1 && object && !obj) {
            images |= name == "images";
            categories |= name == "categories";
            annotations |= name == "annotations";
            in_annotations = name == "annotations";
        }
        see(depth, name);
    }
    void scalar(size_t d, View key, size_t, size_t, View) { see(d, key); }
    void finish(size_t d, View, size_t, size_t, size_t) {
        if (d == 1 && object) {
            in_annotations = false;
        }
    }
};
} // namespace
std::vector<Evidence> probe(io::Reader input, ResourceKey source, const Limits &l) {
    Probe seen;
    bool partial = input.remaining() > l.bytes;
    auto prefix = input.window({input.tell(), std::min(input.remaining(), l.bytes)});
    try {
        parse(prefix, source, l, seen);
    } catch (const Invalid &e) {
        if (!partial || e.fault != Fault::syntax) {
            throw;
        }
    }
    std::vector<Evidence> out;
    for (auto task : {Task::instances, Task::keypoints, Task::panoptic, Task::boxes, Task::masks,
                      Task::poses}) {
        bool ground = !results(task);
        bool frame = ground ? seen.images && seen.categories && seen.annotations : seen.score;
        bool geometry = task == Task::panoptic                           ? seen.segments
                        : task == Task::keypoints || task == Task::poses ? seen.points
                        : task == Task::masks                            ? seen.mask
                                                                         : seen.box;
        bool conflicts = (seen.root && seen.object != ground) ||
                         (seen.segments && task != Task::panoptic) ||
                         (seen.points && task != Task::keypoints && task != Task::poses);
        bool ok = frame && seen.image && (seen.category || task == Task::panoptic) && geometry;
        auto signal = conflicts        ? Signal::contradicts
                      : ok && !partial ? Signal::structure
                                       : Signal::missing;
        out.push_back({profile(task).key, signal, source.id, 0,
                       conflicts ? "Incompatible task"
                       : partial ? "Incomplete JSON prefix"
                       : ok      ? "Matching record fields"
                                 : "Need task-specific rows"});
    }
    return out;
}
} // namespace didpix::fmt::coco
