#include <didpix/apps/playground/labels.hpp>

#include <numeric>

namespace didpix::apps::playground {

namespace {

struct Batch {
    std::vector<ann::Attachment> shapes;
    std::vector<size_t> owners;
    std::vector<pipe::Label> labels;

    // Move surviving geometry into temporary owners before borrowing it for
    // the next transform. Never connect separated line fragments.
    void prepare(std::span<const pipe::Label> input, std::vector<pipe::Derived> &rows,
                 size_t limit) {
        shapes.clear();
        owners.clear();
        labels.clear();
        auto add = [&](size_t i, ann::Geometry geometry) {
            if (shapes.size() == limit) {
                throw std::length_error("Too many surviving label fragments");
            }
            auto &s = input[i].shape;
            shapes.push_back({s.id, s.object, s.version, s.space, std::move(geometry)});
            owners.push_back(i);
        };
        for (size_t i = 0; i < rows.size(); ++i) {
            auto &row = rows[i];
            if (!row.geometry) {
                continue;
            }
            add(i, std::move(*row.geometry));
            for (auto &part : row.fragments) {
                add(i, std::move(part));
            }
            row.geometry.reset();
            row.fragments.clear();
        }
        labels.reserve(shapes.size());
        for (size_t i = 0; i < shapes.size(); ++i) {
            auto &source = input[owners[i]];
            labels.push_back({source.origin, shapes[i], source.category, source.anchor});
        }
    }
};

void merge(std::vector<pipe::Derived> &rows, std::span<const size_t> owners,
           std::vector<pipe::Derived> mapped) {
    for (size_t i = 0; i < mapped.size(); ++i) {
        auto &target = rows[owners[i]];
        auto &part = mapped[i];
        if (!target.geometry) {
            target = std::move(part);
        } else if (part.geometry) {
            target.fragments.push_back(std::move(std::get<ann::Line>(*part.geometry)));
            for (auto &fragment : part.fragments) {
                target.fragments.push_back(std::move(fragment));
            }
        }
    }
}

void history(Labels &out, std::span<const size_t> owners, data::Id stage, size_t max_changes) {
    std::optional<size_t> last;
    for (auto i : owners) {
        if (last == i) {
            continue;
        }
        last = i;
        if (out.changes.size() == max_changes) {
            throw std::length_error("Label history limit");
        }
        auto &row = out.rows[i];
        out.changes.push_back({stage, i, !row.geometry, row.evidence.visibility, row.outside});
    }
}

} // namespace

Labels labels(const Result &result, std::span<const pipe::Label> input,
              const ann::Skeleton *skeleton, pipe::LabelLimits limits, size_t max_changes) {
    if (limits.stop.stop_requested()) {
        throw data::Cancelled();
    }
    if (input.size() > limits.shapes) {
        throw std::length_error("Label count exceeds budget");
    }
    for (auto &item : input) {
        if (limits.stop.stop_requested()) {
            throw data::Cancelled();
        }
        if (item.origin != pipe::Origin{result.source().key.id, result.source().revision}) {
            throw std::invalid_argument("Label from another source revision");
        }
    }
    Labels out;
    Batch batch;
    std::span<const pipe::Label> active = input;

    size_t index = 0;
    for (auto &step : result.recipe().steps()) {
        if (!step.enabled) {
            continue;
        }
        if (index == result.records().size()) {
            break;
        }
        auto &record = result.records()[index++];
        if (!record.placement) {
            continue;
        }
        if (!out.rows.empty()) {
            batch.prepare(input, out.rows, limits.shapes);
            active = batch.labels;
        }
        auto &warp = std::get<Warp>(step.operation).operation;
        auto reflect = std::get_if<pipe::Reflect>(&warp);
        auto mirror = reflect && reflect->horizontal ? skeleton : nullptr;
        auto mapped = pipe::labels(active, *record.placement, mirror, limits);
        if (out.rows.empty()) {
            batch.owners.resize(input.size());
            std::iota(batch.owners.begin(), batch.owners.end(), 0);
            out.rows = std::move(mapped);
        } else {
            merge(out.rows, batch.owners, std::move(mapped));
        }
        history(out, batch.owners, record.id, max_changes);
    }
    // A photometric-only recipe keeps the exact source representation.
    if (out.rows.empty()) {
        out.rows.reserve(input.size());
        for (auto &l : input) {
            auto &s = l.shape;
            pipe::Witness witness{l.origin, s.object, s.id, s.version, l.category, l.anchor};
            out.rows.push_back({{witness}, s.geometry});
        }
    }
    return out;
}

} // namespace didpix::apps::playground
