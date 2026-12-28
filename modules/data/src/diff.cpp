#include <didpix/data/diff.hpp>
#include <algorithm>
#include <tuple>

namespace didpix::data {

namespace {

void mark(Aspects &fields, Aspect a) {
    fields.set(static_cast<std::size_t>(a));
}

void check(bool valid) {
    if (!valid) {
        throw std::invalid_argument("Invalid comparison input");
    }
}

// A geometry correction can advance the object version without relabeling it.
auto order(const Label &x) {
    return std::tuple(x.focus.document, x.focus.object.id, x.label, x.uncertain);
}

auto order(const Coverage &x) {
    return std::tuple(x.document, x.file, x.state, x.scope, x.ignored);
}

template <class T> bool equal(std::span<const T> a, std::span<const T> b, const Limits &l) {
    if (a.size() != b.size()) {
        return false;
    }
    auto matches = [](auto &x, auto &y) { return order(x) == order(y); };
    if (std::ranges::equal(a, b, matches)) {
        return true;
    }
    auto less = [](auto &x, auto &y) { return order(x) < order(y); };
    if (std::ranges::is_sorted(a, less) && std::ranges::is_sorted(b, less)) {
        return false;
    }
    std::size_t used = 0;
    l.charge(used, a.size(), 2 * sizeof(T));
    std::vector<T> x(a.begin(), a.end()), y(b.begin(), b.end());
    std::ranges::sort(x, less);
    std::ranges::sort(y, less);
    return std::ranges::equal(x, y, matches);
}

// Missing or incompatible evidence is tracked independently of proven differences.
// Each comparison can contribute to both sets, so no phase short-circuits the next.
struct Comparison {
    const Sample &before;
    const Sample &after;
    Difference &d;

    void change(Aspect bit, bool differs) {
        if (differs) {
            mark(d.changed, bit);
        }
    }

    void evidence(Aspect bit, const auto &x, const auto &y) {
        if (x && y) {
            change(bit, x != y);
        } else if (x || y) {
            mark(d.unknown, bit);
        }
    }

    void fingerprint(Aspect bit, const auto &x, const auto &y) {
        if (!x || !y || x->algorithm != y->algorithm || x->profile != y->profile) {
            mark(d.unknown, bit);
        } else {
            change(bit, x->value != y->value);
        }
    }

    void metadata(const Limits &l) {
        change(Aspect::locator, before.locator != after.locator);
        change(Aspect::alias, before.alias != after.alias);
        change(Aspect::quarantine, before.quarantined != after.quarantined);
        change(Aspect::lineage, before.synthetic != after.synthetic);
        evidence(Aspect::metadata, before.metadata, after.metadata);
        evidence(Aspect::geometry, before.geometry, after.geometry);
        change(Aspect::coverage, !equal(before.coverage, after.coverage, l) ||
                                     before.labels_complete != after.labels_complete);
        if (!equal(before.labels, after.labels, l)) {
            if (before.labels_complete && after.labels_complete) {
                mark(d.changed, Aspect::classes);
            } else {
                mark(d.unknown, Aspect::classes);
            }
        }
    }

    void media(const Limits &l) {
        bool same_source = before.slots.size() == after.slots.size();
        for (auto &x : before.slots) {
            l.check();
            auto y = after.role(x.role);
            if (!y) {
                same_source = false;
                continue;
            }
            change(Aspect::asset, x.asset != y->asset);
            change(Aspect::source, x.source != y->source || x.modality != y->modality ||
                                       x.stream != y->stream || x.frame != y->frame ||
                                       x.state != y->state || x.elements != y->elements);
            change(Aspect::timing, x.timebase != y->timebase || x.segment != y->segment ||
                                       x.interval != y->interval || x.time != y->time ||
                                       x.tick != y->tick || x.sync != y->sync);
            change(Aspect::calibration, x.calibration != y->calibration ||
                                            x.coordinates != y->coordinates || x.units != y->units);
            evidence(Aspect::dimensions, x.extent, y->extent);
            if (x.encoded || y->encoded || !x.asset || x.asset != y->asset ||
                before.locator != after.locator) {
                fingerprint(Aspect::encoded, x.encoded, y->encoded);
            }
            if (!x.asset || x.asset != y->asset || x.frame != y->frame || x.stream != y->stream ||
                x.pixels || y->pixels || before.locator != after.locator) {
                fingerprint(Aspect::pixels, x.pixels, y->pixels);
            }
        }
        if (!same_source) {
            mark(d.changed, Aspect::source);
            mark(d.unknown, Aspect::encoded);
            mark(d.unknown, Aspect::pixels);
        }
        if (before.slots.empty() && after.slots.empty() && before.locator != after.locator) {
            mark(d.unknown, Aspect::encoded);
            mark(d.unknown, Aspect::pixels);
        }
    }

    void annotations() {
        change(Aspect::annotation, before.documents.size() != after.documents.size());
        for (auto &x : before.documents) {
            auto y = after.document(x.head.id);
            if (!y) {
                mark(d.changed, Aspect::annotation);
                continue;
            }
            change(Aspect::annotation, x.head != y->head || x.layer != y->layer);
            change(Aspect::schema, x.schema != y->schema);
            change(Aspect::review, x.review != y->review);
            if (x.head != y->head) {
                if (!before.geometry || !after.geometry) {
                    mark(d.unknown, Aspect::geometry);
                }
                if (!before.labels_complete || !after.labels_complete) {
                    mark(d.unknown, Aspect::classes);
                }
            }
        }
    }
};

} // namespace

Aspects compare(const Manifest &a, const Manifest &b) {
    Aspects bits;
    if (a.classes != b.classes) {
        mark(bits, Aspect::classes);
    }
    if (a.schema != b.schema) {
        mark(bits, Aspect::schema);
    }
    if (a.groups != b.groups) {
        mark(bits, Aspect::groups);
    }
    if (a.lineage != b.lineage) {
        mark(bits, Aspect::lineage);
    }
    if (a.partitions != b.partitions) {
        mark(bits, Aspect::partition);
    }
    if (a.complete != b.complete) {
        mark(bits, Aspect::membership);
    }
    return bits;
}

Difference compare(const Sample *a, const Sample *b, bool known, Limits l) {
    check(a || b);
    l.check();
    Difference d{};
    if (a) {
        d.before = a->ref;
    }
    if (b) {
        d.after = b->ref;
    }
    if (!a || !b) {
        d.kind = known ? (a ? Kind::removed : Kind::added) : Kind::unresolved;
        mark(known ? d.changed : d.unknown, Aspect::membership);
        return d;
    }
    Comparison comparison{*a, *b, d};
    comparison.metadata(l);
    comparison.media(l);
    comparison.annotations();
    if (d.changed.any()) {
        d.kind = Kind::modified;
    } else if (d.unknown.any() || a->ref != b->ref) {
        d.kind = Kind::unresolved;
    } else {
        d.kind = Kind::equivalent;
    }
    return d;
}

Differences diff(const Snapshot &a, const Snapshot &b, std::size_t count, bool include,
                 std::optional<DiffCursor> after, Limits l) {
    l.check();
    check(a.version().id == b.version().id && count > 0);
    DiffCursor cursor{a.version(), b.version(), 0, 0, 0, 0, include};
    if (after) {
        check(after->before == cursor.before && after->after == cursor.after &&
              after->include_equal == include);
        cursor = *after;
    }
    auto row = [](auto &s, std::size_t block, std::size_t index) -> const Sample * {
        if (block == s.blocks()) {
            check(!index);
            return nullptr;
        }
        check(block < s.blocks() && index < s.block(block).rows().size());
        return &s.block(block).rows()[index];
    };
    auto advance = [](auto &s, auto &block, auto &index) {
        if (++index == s.block(block).rows().size()) {
            ++block;
            index = 0;
        }
    };
    Differences out;
    out.manifest = compare(a.manifest(), b.manifest());
    std::size_t bytes = 0;
    for (;;) {
        l.check();
        auto x = row(a, cursor.left_block, cursor.left_row),
             y = row(b, cursor.right_block, cursor.right_row);
        if (!x && !y) {
            out.complete = a.manifest().complete && b.manifest().complete;
            break;
        }
        if (out.rows.size() == count || out.examined == l.rows) {
            check(out.examined != 0);
            out.next = cursor;
            break;
        }
        // Equal first-row addresses identify a shared immutable block. A resumed
        // cursor inside that block still has to account for the remaining rows.
        if (!include && x && x == y && !cursor.left_row && !cursor.right_row &&
            out.manifest.none()) {
            ++out.shared;
            ++cursor.left_block;
            ++cursor.right_block;
            continue;
        }
        if (x && y && x->ref.key != y->ref.key) {
            if (x->ref.key < y->ref.key) {
                y = nullptr;
            } else {
                x = nullptr;
            }
        }
        auto d = compare(x, y, x ? b.manifest().complete : a.manifest().complete, l);
        if (include || d.kind != Kind::equivalent) {
            l.emit(out.rows.size() + 1);
            l.charge(bytes, 1, sizeof(Difference));
            out.rows.push_back(d);
        }
        if (x) {
            advance(a, cursor.left_block, cursor.left_row);
        }
        if (y) {
            advance(b, cursor.right_block, cursor.right_row);
        }
        ++out.examined;
    }
    return out;
}

std::vector<Difference> align(const Snapshot &a, const Snapshot &b,
                              std::span<const Correspondence> pairs, Limits l) {
    l.check(pairs.size());
    l.emit(pairs.size());
    std::size_t bytes = 0;
    l.charge(bytes, pairs.size(), 2 * sizeof(Key) + sizeof(Difference));
    std::vector<Key> left, right;
    std::vector<Difference> result;
    for (auto p : pairs) {
        left.push_back(p.before);
        right.push_back(p.after);
    }
    std::ranges::sort(left);
    std::ranges::sort(right);
    for (auto p : pairs) {
        l.check();
        auto x = a.find(p.before), y = b.find(p.after);
        if (!x || !y || std::ranges::equal_range(left, p.before).size() != 1 ||
            std::ranges::equal_range(right, p.after).size() != 1) {
            Difference d{};
            d.kind = Kind::unresolved;
            if (x) {
                d.before = x->ref;
            }
            if (y) {
                d.after = y->ref;
            }
            mark(d.unknown, Aspect::membership);
            result.push_back(d);
        } else {
            result.push_back(compare(x, y, true, l));
        }
    }
    return result;
}

} // namespace didpix::data
