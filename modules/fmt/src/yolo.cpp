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
    Profile p{{"ultralytics.yolo", "1",
               cls      ? "directories"
               : scored ? "trailing-score"
                        : "labels",
               "image", names[size_t(task)]},
              cls ? "category" : "normalized",
              cls                    ? "split/class/path"
              : task == Task::detect ? "cxcywh"
              : task == Task::pose   ? "cxcywh + ordered joints"
                                     : "ordered xy pairs"};
    for (auto &op : p.operations) {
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
    return p;
}
yolo_txt::Grammar grammar(const Manifest &m, Task task, bool scored) {
    detail::validate(m, {});
    using T = yolo_txt::Task;
    switch (task) {
    case Task::detect:
        return {T::detect, 0, 0, scored};
    case Task::segment:
        return {T::segment, 0, 0, scored};
    case Task::obb:
        return {T::obb, 0, 0, scored};
    case Task::pose:
        if (m.pose) {
            return {T::pose, m.pose->joints, m.pose->dimensions, scored};
        }
        break;
    default:
        break;
    }
    throw std::invalid_argument("Missing pose metadata or non-row task");
}
std::vector<Evidence> probe(std::string_view row, ResourceKey source,
                            const std::optional<Pose> &pose, bool scored,
                            const yolo_txt::Limits &l) {
    limit(row.size() > l.bytes || row.size() > l.line);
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
        auto r = yolo_txt::scan(io::Reader(std::as_bytes(std::span(row))), g, 1, {}, l);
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
std::string directory(Split split, size_t category, const Manifest &m, std::string_view relative) {
    if (m.names.size() != m.count) {
        throw std::invalid_argument("Missing class names");
    }
    return prefix(split, m.names.at(category)) + relative_path(relative);
}
Inventory prepare(const Layout &layout, const Manifest &m, Task task, const PairRule &rule,
                  std::span<const List> lists, const LayoutLimits &l) {
    detail::validate(m, {l.bytes, l.bytes, l.entries, l.stop});
    auto entries = layout.entries();
    limit(entries.size() > l.entries || lists.size() > l.entries);
    if (task < Task::detect || task > Task::classify || (task == Task::pose && !m.pose)) {
        throw std::invalid_argument("Invalid task or missing pose shape");
    }
    Inventory result;
    std::vector<Membership> joined;
    auto bytes = l.bytes;
    auto charge = [&](size_t n) {
        limit(n > bytes);
        bytes -= n;
    };
    auto missing = [&](std::string_view path) {
        limit(result.unresolved.size() >= l.matches);
        charge(path.size());
        result.unresolved.emplace_back(path);
    };
    auto add = [&](size_t idx, size_t split, std::optional<size_t> category = {}) {
        poll(l.stop);
        limit(joined.size() >= l.entries || joined.size() >= l.matches);
        joined.push_back({idx, splits[split]});
        result.members.push_back({static_cast<Split>(split), idx, category});
    };
    if (task == Task::classify) {
        if (!lists.empty() || m.names.empty() || rule.media_suffixes.empty()) {
            throw std::invalid_argument("Expected classification directories and names");
        }
        std::map<std::string_view, size_t> by_name;
        for (size_t i = 0; i < m.names.size(); ++i) {
            (void)prefix(Split::train, m.names[i]);
            by_name.emplace(m.names[i], i);
        }
        for (size_t i = 0; i < entries.size(); ++i) {
            poll(l.stop);
            auto value = relative_path(entries[i].path);
            std::string_view s = value;
            auto dot = s.rfind('.');
            if (dot == s.npos || std::ranges::find(rule.media_suffixes, s.substr(dot)) ==
                                     rule.media_suffixes.end()) {
                continue;
            }
            auto slash = s.find('/');
            auto split = std::ranges::find(splits, s.substr(0, slash));
            if (slash == s.npos || split == splits.end()) {
                missing(s);
                continue;
            }
            s.remove_prefix(slash + 1);
            auto end = s.find('/');
            auto name = by_name.find(s.substr(0, end));
            if (end == s.npos || name == by_name.end()) {
                missing(value);
                continue;
            }
            add(i, size_t(split - splits.begin()), name->second);
        }
    } else {
        result.pairs = layout.pair(rule, l);
        // Build one ordered media index. Each directory query then visits
        // only its own descendants, including repeated requested members.
        std::multimap<std::string, size_t, std::less<>> images;
        for (auto &a : result.pairs) {
            poll(l.stop);
            if (a.media) {
                auto &s = entries[*a.media].path;
                charge(s.size());
                images.emplace(relative_path(s), *a.media);
            }
        }
        std::map<std::string, std::span<const std::string>> files;
        for (auto &list : lists) {
            charge(list.path.size());
            if (!files.emplace(path(list.path), list.members).second) {
                throw std::invalid_argument("Duplicate split list");
            }
        }
        auto single = [&](const std::string &p, size_t split) {
            auto [i, end] = images.equal_range(p);
            if (i == end || std::next(i) != end) {
                missing(p);
            } else {
                add(i->second, split);
            }
        };
        std::array refs = {&m.train, &m.val, &m.test};
        for (size_t split = 0; split < refs.size(); ++split) {
            for (auto &ref : *refs[split]) {
                poll(l.stop);
                auto p = path(ref);
                if (auto list = files.find(p); list != files.end()) {
                    for (auto &member : list->second) {
                        poll(l.stop);
                        single(path(member), split);
                    }
                } else if (images.contains(p)) {
                    single(p, split);
                } else {
                    p += '/';
                    auto i = images.lower_bound(p);
                    if (i == images.end() || !i->first.starts_with(p)) {
                        missing(ref);
                    }
                    for (; i != images.end() && i->first.starts_with(p); ++i) {
                        add(i->second, split);
                    }
                }
            }
        }
    }
    result.conflicts = layout.splits(joined, l);
    return result;
}
} // namespace didpix::fmt::yolo
