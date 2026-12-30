#include "coco_json.hpp"
#include <algorithm>
#include <charconv>

namespace didpix::fmt::coco {

namespace {

using namespace detail;
using View = std::string_view;

Table table(View name) {
    if (name == "images") {
        return Table::images;
    }
    if (name == "categories") {
        return Table::categories;
    }
    if (name == "licenses") {
        return Table::licenses;
    }
    if (name == "annotations") {
        return Table::annotations;
    }
    return Table::metadata;
}

template <class T>
auto lookup(const std::vector<T> &rows, Id id) {
    auto i = std::ranges::lower_bound(rows, id, {}, &T::id);
    return i != rows.end() && i->id == id ? &*i : nullptr;
}

// Retain byte ranges and foreign keys during the streaming pass. A table
// can refer to any later table, so resolve links only after reading the root.
struct IndexBuilder {
    ResourceKey source;
    Task task;
    const Limits &limits;
    std::vector<Row> &rows;
    Catalog &catalog;
    std::vector<size_t> &annotations;
    size_t remaining_bytes;
    Table active = Table::metadata;
    std::array<bool, 4> tables_seen{};
    size_t values = 0, extensions = 0;
    Row row{Table::metadata, {0, 0}};
    mask::Shape shape{};
    size_t joints = 0;
    std::vector<std::pair<Id, size_t>> segments = {};
    bool in_segments = false;

    // A results array is the root. Dataset arrays sit one level below it.
    size_t row_depth() const { return results(task) ? 1 : 2; }

    [[noreturn]] void fail(Fault fault, View key, size_t at, std::optional<Id> id = {}) const {
        throw Invalid(fault, std::string(key), source, at, id);
    }

    void charge(size_t n) {
        limit(n > remaining_bytes);
        remaining_bytes -= n;
    }

    void count_value(size_t start) {
        limit(values >= limits.values || start - row.range.offset() > limits.record);
        ++values;
    }

    void reserve_row() {
        limit(rows.size() >= limits.rows);
        charge(sizeof(Row) + 2 * sizeof(size_t));
    }

    void metadata(View name, size_t start, size_t end) {
        reserve_row();
        limit(end - start > limits.record || end - start > limits.extensions - extensions);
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
                tables_seen[size_t(active)] = true;
            } else {
                row = {Table::metadata, {at, 0}};
                values = 0;
            }
            return;
        }
        if (depth == row_depth() && active != Table::metadata) {
            if (!object) {
                fail(Fault::type, "table row", at);
            }
            reserve_row();
            row = {active, {at, 0}};
            values = 0;
            shape = {};
            joints = 0;
            in_segments = false;
        }
        count_value(at);
        if (depth != row_depth() + 1 || active == Table::metadata) {
            return;
        }

        // A container in place of a scalar ID must fail at its opening byte.
        const bool license = active == Table::images && name == "license";
        const bool reference =
            active == Table::annotations && (name == "category_id" || name == "image_id");
        if (name == "id" || license || reference) {
            fail(Fault::type, name, at);
        }
        if (active == Table::annotations && name == "segments_info") {
            if (task != Task::panoptic || object) {
                fail(Fault::task, name, at);
            }
            in_segments = true;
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
        if (depth == row_depth() && active != Table::metadata) {
            fail(Fault::type, "table row", at);
        }
        count_value(at);
        if (depth == row_depth() + 3 && in_segments && key == "category_id") {
            limit(segments.size() >= limits.rows);
            charge(sizeof(segments.front()));
            segments.emplace_back(integer(raw, key, at), at);
        }
        if (depth != row_depth() + 1 || active == Table::metadata) {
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
        if (depth == row_depth() + 1 && active == Table::categories && name == "keypoints") {
            joints = n;
        }
        if (depth == row_depth() + 1 && name == "segments_info") {
            in_segments = false;
        }
        if (depth != row_depth()) {
            return;
        }
        limit(end - start > limits.record);
        row.range = {start, end - start};
        const bool optional_id =
            active == Table::annotations && (results(task) || task == Task::panoptic);
        if (!row.id && !optional_id) {
            fail(Fault::missing, "id", start);
        }
        if (active == Table::images) {
            if (!shape.width || !shape.height) {
                fail(Fault::missing, "image dimensions", start, row.id);
            }
            frame(shape, limits);
            charge(sizeof(ImageRef));
            catalog.images.push_back({*row.id, shape});
        } else if (active == Table::categories) {
            limit(joints > limits.vertices);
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

    auto row_key(size_t index) const { return std::pair(rows[index].table, *rows[index].id); }

    std::vector<size_t> index_ids() const {
        // Keep physical row order. Sort only the compact row indices.
        std::vector<size_t> by_id;
        by_id.reserve(rows.size());
        for (size_t i = 0; i < rows.size(); ++i) {
            if (rows[i].id) {
                by_id.push_back(i);
            }
        }
        const auto key = [&](size_t index) { return row_key(index); };
        std::ranges::sort(by_id, {}, key);
        if (auto i = std::ranges::adjacent_find(by_id, {}, key); i != by_id.end()) {
            fail(Fault::duplicate, "id", rows[*i].range.offset(), rows[*i].id);
        }
        return by_id;
    }

    void prepare_catalog() {
        auto sort_unique = [&]<class T>(std::vector<T> &entries) {
            std::ranges::sort(entries, {}, &T::id);
            if (auto i = std::ranges::adjacent_find(entries, {}, &T::id); i != entries.end()) {
                fail(Fault::duplicate, "catalog.id", 0, i->id);
            }
        };
        sort_unique(catalog.images);
        sort_unique(catalog.categories);
        for (auto &image : catalog.images) {
            frame(image.shape, limits);
        }
    }

    void validate_references(std::span<const size_t> by_id) const {
        const auto key = [&](size_t index) { return row_key(index); };
        for (const auto &entry : rows) {
            poll(limits);
            auto at = entry.range.offset();
            if (entry.license) {
                const auto license = std::pair(Table::licenses, *entry.license);
                if (!std::ranges::binary_search(by_id, license, {}, key)) {
                    fail(Fault::dangling, "license", at, entry.license);
                }
            }
            if (entry.image && !lookup(catalog.images, *entry.image)) {
                fail(Fault::dangling, "image_id", at, entry.image);
            }
            if (entry.category && !lookup(catalog.categories, *entry.category)) {
                fail(Fault::dangling, "category_id", at, entry.category);
            }
        }
        for (auto [id, at] : segments) {
            if (!lookup(catalog.categories, id)) {
                fail(Fault::dangling, "segment.category_id", at, id);
            }
        }
    }

    void group_annotations() {
        // Break image ties by input position so select() preserves source order.
        std::ranges::sort(annotations, {}, [&](size_t i) { return std::pair(*rows[i].image, i); });
        if (task == Task::panoptic) {
            auto i = std::ranges::adjacent_find(annotations, {},
                                                [&](size_t j) { return rows[j].image; });
            if (i != annotations.end()) {
                fail(Fault::duplicate, "panoptic.image_id", rows[*i].range.offset(),
                     rows[*i].image);
            }
        }
    }

    void resolve(std::vector<size_t> &image_rows) {
        poll(limits);
        auto seen = [&](Table table) { return tables_seen[size_t(table)]; };
        if (!results(task) &&
            (!seen(Table::images) || !seen(Table::categories) || !seen(Table::annotations))) {
            fail(Fault::missing, "dataset tables", 0);
        }

        const auto by_id = index_ids();
        prepare_catalog();
        validate_references(by_id);
        // by_id and the catalog already agree on image order. The second
        // per-row index slot reserved in reserve_row holds this position.
        if (!results(task)) {
            image_rows.reserve(catalog.images.size());
            for (auto i : by_id) {
                if (rows[i].table == Table::images) {
                    image_rows.push_back(i);
                }
            }
        }
        group_annotations();
        poll(limits);
    }
};

} // namespace

Index::Index(io::Reader input, ResourceKey revision, Task task, const Catalog *external,
             const Limits &limits)
    : task_(task), revision_(revision), bytes_(input.remaining()), catalog_{revision, {}, {}} {
    if (task < Task::instances || task > Task::poses || results(task) != (external != nullptr)) {
        throw std::invalid_argument("COCO results require an external catalog only");
    }
    poll(limits);
    IndexBuilder index{revision, task, limits, rows_, catalog_, annotations_, limits.index};
    if (external) {
        limit(external->images.size() > limits.rows || external->categories.size() > limits.rows);
        limit(external->images.size() > limits.index / sizeof(ImageRef) ||
              external->categories.size() > limits.index / sizeof(CategoryRef));
        index.charge(external->images.size() * sizeof(ImageRef));
        index.charge(external->categories.size() * sizeof(CategoryRef));
        catalog_ = *external;
    }
    parse(input, revision, limits, index);
    index.resolve(image_rows_);
}

std::span<const size_t> Index::select(Id image) const & {
    auto range = std::ranges::equal_range(annotations_, image, {},
                                          [&](size_t i) { return *rows_[i].image; });
    return {range.begin(), range.end()};
}

const ImageRef &Index::image(Id id) const & {
    const auto *match = lookup(catalog_.images, id);
    if (!match) {
        throw std::out_of_range("Unknown image");
    }
    return *match;
}

size_t Index::image_row(Id id) const {
    if (image_rows_.empty()) {
        throw std::out_of_range("No physical COCO image record");
    }
    return image_rows_[static_cast<size_t>(&image(id) - catalog_.images.data())];
}

const CategoryRef &Index::category(Id id) const & {
    const auto *match = lookup(catalog_.categories, id);
    if (!match) {
        throw std::out_of_range("Unknown category");
    }
    return *match;
}

} // namespace didpix::fmt::coco
