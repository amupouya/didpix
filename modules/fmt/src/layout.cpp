#include <didpix/fmt/layout.hpp>
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <system_error>
#include <tuple>

namespace didpix::fmt {

namespace {

void check(const LayoutLimits &limits, size_t count) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
    if (count > limits.entries) {
        throw std::length_error("Layout entry limit");
    }
}

template <class T>
void emit(std::vector<T> &out, T item, const LayoutLimits &limits) {
    if (out.size() >= limits.matches) {
        throw std::length_error("Layout match limit");
    }
    out.push_back(std::move(item));
}

void charge(size_t &left, size_t size) {
    if (size > left) {
        throw std::length_error("Layout text limit");
    }
    left -= size;
}

std::string prefix(std::string_view root, PathCase policy) {
    return root.empty() ? std::string{} : relative_path(root, policy) + "/";
}

std::string suffix(std::string_view s, PathCase policy) {
    if (!s.starts_with('.') || s.size() < 2 || s.find('.', 1) != s.npos ||
        s.find_first_of("/\\") != s.npos) {
        throw std::invalid_argument("Invalid layout suffix");
    }
    return relative_path(s, policy);
}

struct Endpoint {
    std::string_view stem;
    size_t index;
    bool label;
};

} // namespace

io::Reader Embedded::open(const Entry &resource, io::Reader reader) const {
    if (resource.key != parent || resource.size != reader.remaining() ||
        (resource.state != State::present && resource.state != State::empty)) {
        throw std::invalid_argument("Stale or unavailable resource");
    }
    return reader.window({reader.tell(), reader.remaining()}).window(range);
}

std::string relative_path(std::string_view path, PathCase policy) {
    if (path.empty() || policy > PathCase::ascii_fold) {
        throw std::invalid_argument("Invalid layout path or case policy");
    }
    std::string out(path);
    size_t start = 0;
    for (size_t i = 0; i < out.size(); ++i) {
        char &c = out[i];
        if (!c || c == ':') {
            throw std::invalid_argument("Path requires a logical relative name");
        }
        if (c == '\\') {
            c = '/';
        }
        if (c == '/') {
            auto part = path.substr(start, i - start);
            if (part.empty() || part == ".." || part == ".") {
                throw std::invalid_argument("Invalid path component");
            }
            start = i + 1;
        }
        if (policy == PathCase::ascii_fold && c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    auto tail = path.substr(start);
    if (tail.empty() || tail == "." || tail == "..") {
        throw std::invalid_argument("Invalid final path component");
    }
    return out;
}

Layout::Layout(std::vector<Entry> entries, PathCase policy, const LayoutLimits &limits)
    : policy_(policy), entries_(std::move(entries)) {
    check(limits, entries_.size());
    if (policy > PathCase::ascii_fold) {
        throw std::invalid_argument("Invalid path case policy");
    }
    auto left = limits.bytes;
    paths_.reserve(entries_.size());
    for (auto &e : entries_) {
        check(limits, 0);
        charge(left, e.path.size());
        charge(left, e.role.size());
        charge(left, e.path.size());
        if (e.state > State::unlabelled ||
            (e.size && (e.state == State::empty || e.state == State::missing))) {
            throw std::invalid_argument("Inconsistent layout state");
        }
        if (e.state == State::present && !e.size) {
            e.state = State::empty;
        }
        paths_.push_back(relative_path(e.path, policy_));
    }
    order_.resize(entries_.size());
    std::iota(order_.begin(), order_.end(), size_t{0});
    keys_ = order_;
    auto path_less = [&](size_t a, size_t b) {
        return paths_[a] != paths_[b] ? paths_[a] < paths_[b] : a < b;
    };
    if (!std::ranges::is_sorted(order_, path_less)) {
        std::ranges::sort(order_, path_less);
    }
    auto key_less = [&](size_t a, size_t b) {
        return entries_[a].key != entries_[b].key ? entries_[a].key < entries_[b].key : a < b;
    };
    if (!std::ranges::is_sorted(keys_, key_less)) {
        std::ranges::sort(keys_, key_less);
    }
    check(limits, 0);
}

std::span<const size_t> Layout::find(std::string_view path) const & {
    auto key = relative_path(path, policy_);
    auto matches = std::ranges::equal_range(
        order_, key, {}, [&](size_t i) -> const std::string & { return paths_[i]; });
    return {matches.begin(), matches.end()};
}

std::vector<Collision> Layout::conflicts(const LayoutLimits &limits) const {
    check(limits, order_.size());
    std::vector<Collision> out;
    std::string key;
    for (size_t pos = 0; pos < order_.size(); ++pos) {
        if (!(pos % 1024)) {
            check(limits, 0);
        }
        auto i = order_[pos];
        if (pos) {
            auto j = order_[pos - 1];
            if (paths_[i] == paths_[j]) {
                emit(out,
                     {entries_[i].path == entries_[j].path ? Conflict::duplicate : Conflict::alias,
                      j, i},
                     limits);
            }
            auto a = keys_[pos - 1], b = keys_[pos];
            if (entries_[a].key == entries_[b].key) {
                emit(out, {Conflict::duplicate_key, a, b}, limits);
            }
        }
        // Intervening names such as "a.txt" may sort between "a" and "a/b".
        key.assign(paths_[i]).push_back('/');
        auto first = std::ranges::lower_bound(
            order_, key, {}, [&](size_t j) -> const std::string & { return paths_[j]; });
        if (first != order_.end() && paths_[*first].starts_with(key)) {
            emit(out, {Conflict::prefix, i, *first}, limits);
        }
    }
    return out;
}

std::vector<Collision> Layout::splits(std::span<const Membership> members,
                                      const LayoutLimits &limits) const {
    check(limits, members.size());
    std::vector<size_t> rows(members.size());
    std::iota(rows.begin(), rows.end(), size_t{0});
    for (auto m : members) {
        if (m.entry >= entries_.size() || m.split.empty()) {
            throw std::invalid_argument("Invalid split membership");
        }
    }
    auto key = [&](size_t i) {
        return std::tuple(entries_[members[i].entry].key, members[i].split, i);
    };
    std::ranges::sort(rows, {}, key);
    std::vector<Collision> out;
    for (size_t i = 1; i < rows.size(); ++i) {
        if (!(i % 1024)) {
            check(limits, 0);
        }
        auto a = rows[i - 1], b = rows[i];
        if (entries_[members[a].entry].key == entries_[members[b].entry].key) {
            emit(out,
                 {members[a].split == members[b].split ? Conflict::repeated_member
                                                       : Conflict::overlap,
                  a, b},
                 limits);
        }
    }
    return out;
}

std::vector<Association> Layout::pair(const PairRule &rule, const LayoutLimits &limits) const {
    check(limits, entries_.size());
    auto bytes = limits.bytes;
    charge(bytes, rule.media_root.size());
    charge(bytes, rule.label_root.size());
    charge(bytes, rule.label_suffix.size());
    auto images = prefix(rule.media_root, policy_), labels = prefix(rule.label_root, policy_);
    auto label = suffix(rule.label_suffix, policy_);
    if (rule.media_suffixes.empty()) {
        throw std::invalid_argument("Missing media suffixes");
    }
    check(limits, rule.media_suffixes.size());
    std::vector<std::string> suffixes;
    for (auto s : rule.media_suffixes) {
        charge(bytes, s.size());
        suffixes.push_back(suffix(s, policy_));
    }
    std::ranges::sort(suffixes);
    if (std::ranges::adjacent_find(suffixes) != suffixes.end() ||
        std::ranges::binary_search(suffixes, label)) {
        throw std::invalid_argument("Conflicting suffixes");
    }
    std::vector<Endpoint> ends;
    for (size_t i = 0; i < paths_.size(); ++i) {
        if (!(i % 1024)) {
            check(limits, 0);
        }
        std::string_view name = paths_[i];
        auto dot = name.rfind('.');
        if (dot == name.npos) {
            continue;
        }
        auto ext = name.substr(dot);
        bool target = ext == label;
        auto &root = target ? labels : images;
        if (!name.starts_with(root) || (!target && !std::ranges::binary_search(suffixes, ext))) {
            continue;
        }
        if (dot <= root.size() || name[dot - 1] == '/') {
            throw std::invalid_argument("Empty pairing stem");
        }
        ends.push_back({name.substr(root.size(), dot - root.size()), i, target});
    }
    std::ranges::sort(ends, {}, [](auto &e) { return std::tuple(e.stem, e.label, e.index); });
    using enum Association::Kind;
    std::vector<Association> out;
    for (size_t i = 0; i < ends.size();) {
        check(limits, 0);
        auto j = i + 1;
        while (j < ends.size() && ends[i].stem == ends[j].stem) {
            ++j;
        }
        if (j - i == 2 && !ends[i].label && ends[i + 1].label) {
            auto id = ends[i + 1].index;
            emit(out, {ends[i].index, id, entries_[id].state == State::missing ? missing : paired},
                 limits);
        } else {
            for (size_t k = i; k < j; ++k) {
                auto &e = ends[k];
                auto kind = j - i > 1 ? ambiguous : e.label ? orphan : missing;
                if (e.label) {
                    emit(out, {{}, e.index, kind}, limits);
                } else {
                    emit(out, {e.index, {}, kind}, limits);
                }
            }
        }
        i = j;
    }
    return out;
}

} // namespace didpix::fmt
