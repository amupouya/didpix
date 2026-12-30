#include <didpix/ann/edit.hpp>

namespace didpix::ann {

namespace {

/// Account for logical payloads conservatively, including each pinned
/// reference even if two changes happen to share the same allocation.
class Charge {
public:
    explicit Charge(std::size_t limit) : remaining(limit) {}

    std::size_t remaining;

    void add(std::size_t count, std::size_t size = 1) {
        if (count > remaining / size) {
            throw std::length_error("Edit byte budget exceeded");
        }
        remaining -= count * size;
    }

    template <class Range>
    void items(const Range &range) {
        if constexpr (requires { range.capacity(); }) {
            add(range.capacity(), sizeof(typename Range::value_type));
        } else {
            add(range.size(), sizeof(typename Range::value_type));
        }
    }

    // The outer polygon array owns separate buffers for shells and for each hole.
    void rings(const geo::Polys &polygons) {
        for (const auto &poly : polygons) {
            items(poly.shell);
            items(poly.holes);
            for (const auto &hole : poly.holes) {
                items(hole);
            }
        }
    }

    void attributes(const Label &label) {
        items(label.attributes);
        for (const auto &attr : label.attributes) {
            items(attr.values);
            for (const auto &v : attr.values) {
                if (auto s = std::get_if<std::string>(&v)) {
                    items(*s);
                }
            }
        }
    }

    void attachment(const Attachment &a) {
        add(sizeof(Attachment));
        std::visit(
            [&](const auto &g) {
                if constexpr (requires { g.cells; }) {
                    items(g.cells.spans());
                } else if constexpr (requires { g.ids; }) {
                    items(g.ids);
                } else if constexpr (requires { g.size(); }) {
                    items(g);
                    if constexpr (requires { g.front().shell; }) {
                        rings(g);
                    }
                }
            },
            a.geometry);
    }

    void record(const Record &r) {
        add(sizeof(Record));
        items(r.object.labels);
        for (const auto &label : r.object.labels) {
            attributes(label);
        }
        items(r.shapes);
        for (const auto &a : r.shapes) {
            attachment(a.get());
        }
        items(r.links);
        if (r.track) {
            add(sizeof(Track));
            items(r.track->keys());
            items(r.track->parents());
            for (const auto &k : r.track->keys()) {
                attachment(*k.shape);
            }
        }
        if (r.views) {
            add(sizeof(Views));
            items(r.views->rows());
        }
        if (r.review) {
            items(r.review->events());
            for (const auto &e : r.review->events()) {
                items(e.reason);
                items(e.comment);
            }
        }
    }

    void proposal(const Proposal &p) {
        add(sizeof(Proposal) + sizeof(Candidate));
        items(p.candidate().identity);
        items(p.history());
        for (const auto &e : p.history()) {
            items(e.reason);
        }
    }
};

} // namespace

void Edit::charge(std::size_t limit) {
    Charge cost(limit);
    cost.add(sizeof(Edit));
    cost.items(reason_);
    cost.items(changes_);
    for (const auto &d : changes_) {
        if (d.before) {
            cost.record(*d.before);
        }
        if (d.after) {
            cost.record(*d.after);
        }
    }
    cost.items(answers_);
    for (const auto &d : answers_) {
        if (d.before) {
            cost.proposal(*d.before);
        }
        cost.proposal(*d.after);
    }
    if (stroke_) {
        cost.items(stroke_->patch.changes);
        for (const auto &t : stroke_->patch.changes) {
            cost.items(t.data.spans());
        }
    }
    bytes_ = limit - cost.remaining;
}

} // namespace didpix::ann
