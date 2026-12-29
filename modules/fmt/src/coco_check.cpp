#include "coco_json.hpp"
#include <map>
#include <set>
#include <cmath>

namespace didpix::fmt::coco {
namespace {
using namespace detail;
using View = std::string_view;
void require(bool ok, Fault f, View key) {
    if (!ok) {
        throw Invalid(f, std::string(key));
    }
}
struct Extension {
    size_t values = 0;
    const Limits &l;
    void start(size_t, View, bool, size_t) { limit(++values > l.values); }
    void scalar(size_t, View, size_t, size_t, View) { limit(++values > l.values); }
    void finish(size_t, View, size_t, size_t, size_t) {}
};
struct Check {
    const Dataset &d;
    const Resources &resources;
    const Limits &l;
    std::map<Id, mask::Shape> images = {};
    std::map<Id, size_t> categories = {};
    std::set<Id> licenses = {}, annotations = {};
    size_t extra = 0, budget;
    void charge(size_t n, size_t width) {
        limit(n > budget / width);
        budget -= n * width;
    }
    void fields(const Fields &list, std::initializer_list<View> reserved) {
        std::set<View> seen;
        for (auto &f : list) {
            poll(l);
            limit(f.name.size() > extra);
            extra -= f.name.size();
            limit(f.json.size() > extra);
            extra -= f.json.size();
            require(seen.insert(f.name).second &&
                        std::ranges::find(reserved, f.name) == reserved.end(),
                    Fault::duplicate, f.name);
            Extension ext{0, l};
            parse(io::Reader(std::as_bytes(std::span(f.json))), {}, l, ext);
        }
    }
    void resource(const Layout *layout, const std::string &path) {
        if (!layout) {
            throw Invalid(Fault::missing, "file inventory");
        }
        auto hits = layout->find(path);
        require(hits.size() == 1 && layout->entries()[hits[0]].state == State::present,
                Fault::dangling, path);
    }
    void image(Id id, mask::Shape shape) {
        frame(shape, l);
        require(images.emplace(id, shape).second, Fault::duplicate, "image.id");
    }
    void category(Id id, size_t n) {
        poll(l);
        limit(n > l.vertices);
        require(categories.emplace(id, n).second, Fault::duplicate, "category.id");
    }
    void catalog() {
        if (results(d.task)) {
            require(resources.catalog && d.images.empty() && d.categories.empty() &&
                        d.licenses.empty() && d.metadata.empty(),
                    Fault::task, "result catalog");
            charge(resources.catalog->images.size(), sizeof(ImageRef));
            charge(resources.catalog->categories.size(), sizeof(CategoryRef));
            for (auto &i : resources.catalog->images) {
                image(i.id, i.shape);
            }
            for (auto &c : resources.catalog->categories) {
                category(c.id, c.joints);
            }
            return;
        }
        require(!resources.catalog, Fault::task, "dataset catalog");
        extra = l.extensions;
        fields(d.metadata, {"images", "categories", "annotations", "licenses"});
        for (auto &item : d.licenses) {
            poll(l);
            extra = l.extensions;
            require(licenses.insert(item.id).second, Fault::duplicate, "license.id");
            fields(item.extra, {"id", "name", "url"});
        }
        for (auto &item : d.images) {
            extra = l.extensions;
            image(item.id, item.shape);
            require(!item.license || licenses.contains(*item.license), Fault::dangling,
                    "image.license");
            resource(resources.images, item.file);
            fields(item.extra, {"id", "file_name", "width", "height", "license"});
        }
        for (auto &c : d.categories) {
            extra = l.extensions;
            category(c.id, c.landmarks.size());
            require(!c.name.empty(), Fault::missing, "category.name");
            std::set<View> names;
            for (auto &name : c.landmarks) {
                require(!name.empty() && names.insert(name).second, Fault::duplicate, "keypoints");
            }
            for (auto [a, b] : c.skeleton) {
                require(a && b && a != b && a <= names.size() && b <= names.size(), Fault::dangling,
                        "skeleton");
            }
            fields(c.extra, {"id", "name", "keypoints", "skeleton"});
        }
    }
    void segmentation(const Annotation &a) {
        if (auto r = std::get_if<Rle>(&a.segmentation)) {
            require(r->shape == images.at(a.image), Fault::shape, "segmentation.size");
            auto opts =
                rle::Limits{.counts = l.values, .runs = l.runs, .bytes = l.record, .stop = l.stop};
            std::visit([&](auto &c) { (void)rle::inspect(c, r->shape, opts); }, r->counts);
            fields(r->extra, {"counts", "size"});
        } else if (auto p = std::get_if<Parts>(&a.segmentation)) {
            size_t remaining = l.vertices;
            for (auto &part : *p) {
                poll(l);
                limit(part.size() > remaining);
                remaining -= part.size();
                require(part.size() >= 3, Fault::shape, "polygon");
            }
        }
    }
    void annotation(const Annotation &a) {
        poll(l);
        extra = l.extensions;
        require(images.contains(a.image) && categories.contains(a.category), Fault::dangling,
                "annotation links");
        if (a.id) {
            require(annotations.insert(*a.id).second, Fault::duplicate, "annotation.id");
        }
        if (results(d.task)) {
            require(a.score.has_value(), Fault::missing, "score");
        } else {
            require(a.id.has_value(), Fault::missing, "id");
        }
        if (a.area) {
            require(*a.area >= 0, Fault::range, "area");
        }
        if (a.box) {
            require(a.box->w >= 0 && a.box->h >= 0, Fault::range, "bbox");
        } else {
            require(d.task == Task::poses || d.task == Task::masks, Fault::missing, "bbox");
        }
        if (d.task == Task::masks) {
            require(std::holds_alternative<Rle>(a.segmentation), Fault::task, "segmentation");
        }
        segmentation(a);
        if (d.task == Task::poses || d.task == Task::keypoints) {
            require(!a.points.empty() && categories.at(a.category) == a.points.size(), Fault::shape,
                    "keypoints");
            size_t n = 0;
            for (auto &point : a.points) {
                auto t = point.third;
                if (d.task == Task::keypoints) {
                    require(t == 0 || t == 1 || t == 2, Fault::range, "visibility");
                }
                n += t != 0;
            }
            if (d.task == Task::keypoints || a.visible) {
                require(a.visible == n, Fault::shape, "num_keypoints");
            }
        } else {
            require(a.points.empty() && !a.visible, Fault::task, "keypoints");
        }
        fields(a.extra, {"id", "image_id", "category_id", "area", "bbox", "score", "iscrowd",
                         "segmentation", "keypoints", "num_keypoints", "segments_info"});
    }
    void panoptic() {
        require(d.annotations.empty() && resources.panoptic.size() == d.panoptic.size(),
                Fault::shape, "panoptic sidecars");
        std::map<Id, std::span<const mask::Runs>> masks;
        std::set<size_t> outputs;
        for (auto &side : resources.panoptic) {
            require(masks.emplace(side.image, side.masks).second, Fault::duplicate, "sidecar");
        }
        for (auto &p : d.panoptic) {
            extra = l.extensions;
            require(images.contains(p.image) && masks.contains(p.image), Fault::dangling,
                    "panoptic.image_id");
            resource(resources.labels, p.file);
            require(outputs.insert(resources.labels->find(p.file).front()).second, Fault::duplicate,
                    "panoptic.file_name");
            verify(images.at(p.image), p.segments, masks.at(p.image), l);
            masks.erase(p.image);
            for (auto &s : p.segments) {
                require(categories.contains(s.category), Fault::dangling, "segment.category_id");
                fields(s.extra, {"id", "category_id", "area", "bbox", "iscrowd"});
            }
            fields(p.extra, {"image_id", "file_name", "segments_info"});
        }
    }
    void run() {
        poll(l);
        size_t remaining = l.rows;
        for (auto n : {d.images.size(), d.categories.size(), d.licenses.size(), d.panoptic.size(),
                       d.annotations.size(), d.metadata.size()}) {
            limit(n > remaining);
            remaining -= n;
            charge(n, sizeof(Row) + 2 * sizeof(size_t));
        }
        catalog();
        if (d.task == Task::panoptic) {
            panoptic();
        } else {
            require(d.panoptic.empty() && resources.panoptic.empty(), Fault::task,
                    "unexpected panoptic rows");
            for (auto &a : d.annotations) {
                annotation(a);
            }
        }
        // Count actual escaped bytes and verify UTF-8 before any sink call.
        (void)emit(d, l, {}, nullptr);
    }
};
} // namespace
Export check(Dataset d, const Resources &r, ExportKey key, std::span<const Finding> findings,
             std::span<const Finding> decisions, const Limits &l) {
    if (key.target != profile(d.task).key) {
        throw std::invalid_argument("COCO export profile mismatch");
    }
    Check c{d, r, l, {}, {}, {}, {}, 0, l.index};
    c.run();
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32,
                           {.rows = l.rows, .bytes = l.index, .stop = l.stop});
    return Export(std::move(d), std::move(plan), l);
}
uint64_t Export::write(const ExportKey &current, const io::Sink &sink, uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    if (!sink) {
        throw std::invalid_argument("Missing COCO destination");
    }
    plan_.require(current);
    return detail::emit(data_, limits_, sink, accepted);
}
} // namespace didpix::fmt::coco
