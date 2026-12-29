#include <didpix/data/snapshot.hpp>
#include <algorithm>

namespace didpix::data {

struct Snapshot::Index {
    struct Block {
        Key first;
        std::size_t start;
        Samples batch;
    };

    Manifest info;
    std::vector<Block> directory;
    std::size_t capacity, count = 0, bytes = 0;

    Index(Manifest m, std::size_t n, Limits l) : info(std::move(m)), capacity(n) {
        l.check();
        if (!n) {
            throw std::invalid_argument("Zero block size");
        }
        l.charge(bytes, info.parents.size(), sizeof(Version));
        auto &parents = info.parents;
        std::ranges::sort(parents);
        if (std::ranges::adjacent_find(parents) != parents.end()) {
            throw std::invalid_argument("Duplicate parent");
        }
        for (auto p : parents) {
            if (p.id != info.version.id || p.revision >= info.version.revision) {
                throw std::invalid_argument("Invalid parent version");
            }
        }
    }

    void add(Samples batch, Limits l) {
        auto rows = batch.rows();
        if (rows.empty() || rows.front().ref.key.dataset != info.version.id ||
            rows.back().ref.key.dataset != info.version.id ||
            (!directory.empty() &&
             directory.back().batch.rows().back().ref.key >= rows.front().ref.key)) {
            throw std::invalid_argument("Invalid snapshot block");
        }
        l.charge(bytes, 1, sizeof(Block));
        l.charge(bytes, batch.bytes(), 1);
        directory.push_back({rows.front().ref.key, count, std::move(batch)});
        count += rows.size();
    }

    void pack(std::span<const Sample> rows, Limits l) {
        while (!rows.empty()) {
            l.check();
            auto n = std::min(capacity, rows.size());
            if (bytes > l.bytes) {
                throw std::length_error("Snapshot budget");
            }
            auto part = l;
            part.bytes -= bytes;
            part.output = Limits::unlimited;
            add(Samples(rows.first(n), part), l);
            rows = rows.subspan(n);
        }
    }

    std::size_t locate(Key k) const {
        if (k.dataset != info.version.id) {
            throw std::invalid_argument("Foreign dataset");
        }
        auto it = std::ranges::upper_bound(directory, k, {}, &Block::first);
        return it == directory.begin() ? 0 : static_cast<std::size_t>(it - directory.begin() - 1);
    }
};

Snapshot Snapshot::from_blocks(Manifest manifest, std::span<const Samples> batches, Limits limits) {
    auto idx = std::make_shared<Index>(std::move(manifest), 1, limits);
    for (const auto &batch : batches) {
        limits.check();
        auto rows = batch.rows();
        if (rows.empty()) {
            continue;
        }
        if (!std::ranges::is_sorted(rows, {}, [](const Sample &s) { return s.ref.key; })) {
            throw std::invalid_argument("Unordered batch");
        }
        idx->capacity = std::max(idx->capacity, rows.size());
        idx->add(batch, limits);
        limits.check(idx->count);
    }
    limits.check();
    return Snapshot(std::move(idx));
}

Snapshot::Snapshot(Manifest m, std::span<const Sample> rows, std::size_t n, Limits l) {
    l.check(rows.size());
    auto idx = std::make_shared<Index>(std::move(m), n, l);
    auto key = [](auto &r) { return r.ref.key; };
    std::vector<Sample> sorted;
    if (!std::ranges::is_sorted(rows, {}, key)) {
        std::size_t scratch = 0;
        l.charge(scratch, rows.size(), sizeof(Sample));
        l.bytes -= scratch;
        sorted.assign(rows.begin(), rows.end());
        std::ranges::sort(sorted, {}, key);
        rows = sorted;
    }
    idx->pack(rows, l);
    l.check();
    index_ = std::move(idx);
}

Snapshot::Snapshot(std::shared_ptr<const Index> index) : index_(std::move(index)) {}

const Manifest &Snapshot::manifest() const & {
    return index_->info;
}

Version Snapshot::version() const {
    return index_->info.version;
}

std::size_t Snapshot::size() const {
    return index_->count;
}

std::size_t Snapshot::bytes() const {
    return index_->bytes;
}

std::size_t Snapshot::blocks() const {
    return index_->directory.size();
}

const Samples &Snapshot::block(std::size_t i) const & {
    return index_->directory.at(i).batch;
}

const Sample *Snapshot::find(Key k) const & {
    auto i = index_->locate(k);
    return blocks() ? block(i).find(k) : nullptr;
}

std::vector<Lookup> Snapshot::lookup(std::span<const Key> keys, Limits l) const {
    l.check(keys.size());
    l.emit(keys.size());
    std::size_t bytes = 0;
    l.charge(bytes, keys.size(), sizeof(Lookup));
    std::vector<Lookup> out;
    out.reserve(keys.size());
    for (auto k : keys) {
        l.check();
        auto s = find(k);
        if (s) {
            out.push_back({Presence::present, s->ref});
        } else {
            out.push_back({manifest().complete ? Presence::absent : Presence::unknown, {}});
        }
    }
    return out;
}

std::size_t Snapshot::lower_bound(Key k) const {
    auto i = index_->locate(k);
    if (!blocks()) {
        return 0;
    }
    auto rows = block(i).rows();
    return index_->directory[i].start +
           static_cast<std::size_t>(
               std::ranges::lower_bound(rows, k, {}, [](auto &r) { return r.ref.key; }) -
               rows.begin());
}

const Sample &Snapshot::at(std::size_t ordinal) const & {
    if (ordinal >= size()) {
        throw std::out_of_range("Snapshot ordinal");
    }
    auto &b =
        *std::prev(std::ranges::upper_bound(index_->directory, ordinal, {}, &Index::Block::start));
    return b.batch.rows()[ordinal - b.start];
}

Page Snapshot::page(std::size_t count, Projection projection, std::optional<Cursor> after,
                    Limits l) const {
    l.check();
    if (!count || projection > Projection::full) {
        throw std::invalid_argument("Invalid page");
    }
    std::size_t i = 0, offset = 0;
    if (after) {
        if (after->snapshot != version() || after->projection != projection || !find(after->last)) {
            throw std::invalid_argument("Stale page cursor");
        }
        i = index_->locate(after->last);
        offset = lower_bound(after->last) - index_->directory[i].start + 1;
    }
    Page page{{}, {}, {}, manifest().complete};
    std::size_t bytes = 0;
    for (; i < blocks(); ++i, offset = 0) {
        auto rows = block(i).rows().subspan(offset);
        if (rows.empty()) {
            continue;
        }
        if (page.rows.size() == count) {
            page.next = Cursor{version(), projection, page.rows.back().ref.key};
            break;
        }
        auto n = std::min(count - page.rows.size(), rows.size());
        l.check(page.rows.size() + n);
        l.emit(page.rows.size() + n);
        l.charge(bytes, n, sizeof(Sample));
        if (projection != Projection::identity) {
            l.charge(bytes, 1, sizeof(Samples));
            l.charge(bytes, block(i).bytes(), 1);
            page.owners.push_back(block(i));
        }
        for (auto s : rows.first(n)) {
            l.check();
            if (projection == Projection::identity) {
                s = Sample{.ref = s.ref};
            }
            if (projection == Projection::metadata) {
                s.labels = {};
                s.coverage = {};
                s.labels_complete = false;
            }
            page.rows.push_back(s);
        }
        if (n < rows.size()) {
            page.next = Cursor{version(), projection, page.rows.back().ref.key};
            break;
        }
    }
    return page;
}

namespace {

// Validate the entire patch stream before allocating replacement blocks.
// Strict ordering lets the merge consume each key at most once.
void check_patches(Version base, const Manifest &next, std::span<const Patch> patches) {
    if (std::ranges::find(next.parents, base) == next.parents.end()) {
        throw std::invalid_argument("Missing base version");
    }
    std::optional<Key> last;
    for (auto &p : patches) {
        if (p.key.dataset != base.id || (last && *last >= p.key) ||
            (p.replacement && p.replacement->ref.key != p.key)) {
            throw std::invalid_argument("Invalid patch order or key");
        }
        last = p.key;
    }
}

} // namespace

Snapshot Snapshot::derive(Manifest next, std::span<const Patch> patches, CopyStats &stats,
                          Limits l) const {
    l.check(patches.size());
    check_patches(version(), next, patches);
    auto idx = std::make_shared<Index>(std::move(next), index_->capacity, l);
    CopyStats cost;
    std::vector<Sample> stage;
    auto flush = [&] {
        if (stage.empty()) {
            return;
        }
        auto before = idx->bytes;
        idx->pack(stage, l);
        cost.copied_bytes += idx->bytes - before - sizeof(Index::Block);
        cost.copied_rows += stage.size();
        ++cost.rebuilt;
        stage.clear();
    };
    auto append = [&](Sample s) {
        if (stage.size() == stage.capacity()) {
            auto n = std::min(index_->capacity, stage.size() + (stage.empty() ? 1 : stage.size()));
            std::size_t growth = 0;
            l.charge(growth, n - stage.size(), sizeof(Sample));
            l.bytes -= growth;
            if (idx->bytes > l.bytes) {
                throw std::length_error("Snapshot scratch limit");
            }
            stage.reserve(n);
        }
        stage.push_back(s);
        if (stage.size() == index_->capacity) {
            flush();
        }
    };
    auto consume = [&](bool exists) {
        if (patches.front().replacement) {
            append(*patches.front().replacement);
        } else if (!exists) {
            throw std::invalid_argument("Cannot remove absent key");
        }
        patches = patches.subspan(1);
    };
    for (auto &b : index_->directory) {
        l.check();
        auto rows = b.batch.rows();
        while (!patches.empty() && patches.front().key < rows.front().ref.key) {
            consume(false);
        }
        if (patches.empty() || patches.front().key > rows.back().ref.key) {
            // Flush prior inserts before sharing a whole block. Packing them
            // together would copy unaffected rows and invalidate the cost report.
            flush();
            idx->add(b.batch, l);
            ++cost.shared;
            continue;
        }
        for (auto s : rows) {
            l.check();
            while (!patches.empty() && patches.front().key < s.ref.key) {
                consume(false);
            }
            if (!patches.empty() && patches.front().key == s.ref.key) {
                consume(true);
            } else {
                append(s);
            }
        }
    }
    while (!patches.empty()) {
        l.check();
        consume(false);
    }
    flush();
    cost.directory_bytes = idx->directory.size() * sizeof(Index::Block);
    l.check();
    stats = cost;
    return Snapshot(std::move(idx));
}

} // namespace didpix::data
