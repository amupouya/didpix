#include "yolo.hpp"
#include <algorithm>
#include <map>
#include <array>

namespace didpix::fmt::yolo {

namespace {

using namespace detail;
constexpr std::array<std::string_view, 3> splits = {"train", "val", "test"};

std::string prefix(Split split, std::string_view name) {
    if (name.find_first_of("/\\") != name.npos) {
        throw std::invalid_argument("Not a class directory");
    }
    return std::string(splits.at(static_cast<size_t>(split))) + "/" + relative_path(name) + "/";
}

} // namespace

Profile profile(Task task, bool scored) {
    constexpr std::array names = {"detect", "segment", "obb", "pose", "classify"};
    if (task < Task::detect || task > Task::classify || (scored && task == Task::classify)) {
        throw std::invalid_argument("Unsupported YOLO task");
    }
    bool cls = task == Task::classify;
    Profile result{{"ultralytics.yolo", "1",
                    cls      ? "directories"
                    : scored ? "trailing-score"
                             : "labels",
                    "image", names[size_t(task)]},
                   cls ? "category" : "normalized",
                   cls                    ? "split/class/path"
                   : task == Task::detect ? "cxcywh"
                   : task == Task::pose   ? "cxcywh + ordered joints"
                                          : "ordered xy pairs"};
    for (auto &op : result.operations) {
        op = {Status::partial,
              "Explicit task and class order. Restricted YAML and logical paths only.",
              "DidPix YOLO profile 1, tests/yolo.cpp",
              cls ? std::vector<std::string>{"class", "path"}
                  : std::vector<std::string>{"class", "coordinates"},
              {"classes"}};
        if (scored) {
            op.fields.push_back("score");
        }
    }
    return result;
}

yolo_txt::Grammar grammar(const Manifest &manifest, Task task, bool scored) {
    detail::validate(manifest, {});
    using T = yolo_txt::Task;
    switch (task) {
    case Task::detect:
        return {T::detect, 0, 0, scored};
    case Task::segment:
        return {T::segment, 0, 0, scored};
    case Task::obb:
        return {T::obb, 0, 0, scored};
    case Task::pose:
        if (manifest.pose) {
            return {T::pose, manifest.pose->joints, manifest.pose->dimensions, scored};
        }
        break;
    default:
        break;
    }
    throw std::invalid_argument("Missing pose metadata or non-row task");
}

std::vector<Evidence> probe(std::string_view row, ResourceKey source,
                            const std::optional<Pose> &pose, bool scored,
                            const yolo_txt::Limits &limits) {
    limit(row.size() > limits.bytes || row.size() > limits.line);
    if (row.ends_with('\n')) {
        row.remove_suffix(1);
    }
    if (row.find('\n') != row.npos) {
        throw std::invalid_argument("Probe requires one physical row");
    }
    std::vector<Evidence> result;
    for (auto task : {Task::detect, Task::segment, Task::obb, Task::pose}) {
        auto key = profile(task, scored).key;
        if (task == Task::pose && !pose) {
            result.push_back({key, Signal::missing, source.id, 0, "Missing kpt_shape"});
            continue;
        }
        auto g = grammar(Manifest{.count = 1, .pose = pose}, task, scored);
        auto r = yolo_txt::scan(io::Reader(std::as_bytes(std::span(row))), g, 1, {}, limits);
        result.push_back({key,
                          r.accepted   ? Signal::structure
                          : r.rejected ? Signal::contradicts
                                       : Signal::missing,
                          source.id, 0,
                          r.accepted   ? "Matching row layout"
                          : r.rejected ? "Row syntax differs"
                                       : "Empty row"});
    }
    return result;
}

std::string directory(Split split, size_t category, const Manifest &manifest,
                      std::string_view relative) {
    if (manifest.names.size() != manifest.count) {
        throw std::invalid_argument("Missing class names");
    }
    return prefix(split, manifest.names.at(category)) + relative_path(relative);
}

namespace {

// Both ways of declaring splits share one budget and retain the original
// layout indices for conflict detection.
struct InventoryBuilder {
    const LayoutLimits &limits;
    Inventory result;
    std::vector<Membership> joined;
    size_t bytes;

    explicit InventoryBuilder(const LayoutLimits &bounds) : limits(bounds), bytes(bounds.bytes) {}

    void charge(size_t n) {
        limit(n > bytes);
        bytes -= n;
    }

    void missing(std::string_view path) {
        limit(result.unresolved.size() >= limits.matches);
        charge(path.size());
        result.unresolved.emplace_back(path);
    }

    void add(size_t idx, size_t split, std::optional<size_t> category = {}) {
        poll(limits.stop);
        limit(joined.size() >= limits.entries || joined.size() >= limits.matches);
        joined.push_back({idx, splits[split]});
        result.members.push_back({static_cast<Split>(split), idx, category});
    }

    void classification(const Layout &layout, const Manifest &manifest, const PairRule &rule,
                        std::span<const List> lists) {
        const auto entries = layout.entries();
        if (!lists.empty() || manifest.names.empty() || rule.media_suffixes.empty()) {
            throw std::invalid_argument("Expected classification directories and names");
        }
        std::map<std::string_view, size_t> by_name;
        for (size_t i = 0; i < manifest.names.size(); ++i) {
            (void)prefix(Split::train, manifest.names[i]);
            by_name.emplace(manifest.names[i], i);
        }
        for (size_t i = 0; i < entries.size(); ++i) {
            poll(limits.stop);
            auto value = relative_path(entries[i].path);
            std::string_view relative = value;
            auto dot = relative.rfind('.');
            if (dot == relative.npos ||
                std::ranges::find(rule.media_suffixes, relative.substr(dot)) ==
                    rule.media_suffixes.end()) {
                continue;
            }
            auto slash = relative.find('/');
            auto split = std::ranges::find(splits, relative.substr(0, slash));
            if (slash == relative.npos || split == splits.end()) {
                missing(relative);
                continue;
            }
            relative.remove_prefix(slash + 1);
            auto end = relative.find('/');
            auto name = by_name.find(relative.substr(0, end));
            if (end == relative.npos || name == by_name.end()) {
                missing(value);
                continue;
            }
            add(i, size_t(split - splits.begin()), name->second);
        }
    }

    void labels(const Layout &layout, const Manifest &manifest, const PairRule &rule,
                std::span<const List> lists) {
        const auto entries = layout.entries();
        result.pairs = layout.pair(rule, limits);
        // Build one ordered media index. Each directory query then visits
        // only its own descendants, including repeated requested members.
        std::multimap<std::string, size_t, std::less<>> images;
        for (const auto &pair : result.pairs) {
            poll(limits.stop);
            if (pair.media) {
                auto &media_path = entries[*pair.media].path;
                charge(media_path.size());
                images.emplace(relative_path(media_path), *pair.media);
            }
        }
        std::map<std::string, std::span<const std::string>> files;
        for (auto &list : lists) {
            charge(list.path.size());
            if (!files.emplace(path(list.path), list.members).second) {
                throw std::invalid_argument("Duplicate split list");
            }
        }
        auto single = [&](const std::string &candidate, size_t split) {
            auto [i, end] = images.equal_range(candidate);
            if (i == end || std::next(i) != end) {
                missing(candidate);
            } else {
                add(i->second, split);
            }
        };
        std::array refs = {&manifest.train, &manifest.val, &manifest.test};
        for (size_t split = 0; split < refs.size(); ++split) {
            for (auto &ref : *refs[split]) {
                poll(limits.stop);
                auto candidate = path(ref);
                if (auto list = files.find(candidate); list != files.end()) {
                    for (auto &member : list->second) {
                        poll(limits.stop);
                        single(path(member), split);
                    }
                } else if (images.contains(candidate)) {
                    single(candidate, split);
                } else {
                    candidate += '/';
                    auto i = images.lower_bound(candidate);
                    if (i == images.end() || !i->first.starts_with(candidate)) {
                        missing(ref);
                    }
                    for (; i != images.end() && i->first.starts_with(candidate); ++i) {
                        add(i->second, split);
                    }
                }
            }
        }
    }
};

} // namespace

Inventory prepare(const Layout &layout, const Manifest &manifest, Task task, const PairRule &rule,
                  std::span<const List> lists, const LayoutLimits &limits) {
    detail::validate(manifest, {limits.bytes, limits.bytes, limits.entries, limits.stop});
    auto entries = layout.entries();
    limit(entries.size() > limits.entries || lists.size() > limits.entries);
    if (task < Task::detect || task > Task::classify || (task == Task::pose && !manifest.pose)) {
        throw std::invalid_argument("Invalid task or missing pose shape");
    }
    InventoryBuilder builder(limits);
    if (task == Task::classify) {
        builder.classification(layout, manifest, rule, lists);
    } else {
        builder.labels(layout, manifest, rule, lists);
    }
    builder.result.conflicts = layout.splits(builder.joined, limits);
    return std::move(builder.result);
}

} // namespace didpix::fmt::yolo
