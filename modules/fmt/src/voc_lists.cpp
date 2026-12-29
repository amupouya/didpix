#include "voc.hpp"
#include <algorithm>
#include <array>

namespace didpix::fmt::voc {

namespace {

using namespace detail;
using View = std::string_view;

void stem(View s) {
    if (s.empty() || s.find_first_of(" \t\r\n\\") != s.npos || relative_path(s) != s) {
        throw Invalid("image stem");
    }
}

View next(View &line) {
    auto start = line.find_first_not_of(" \r\t");
    if (start == line.npos) {
        return {};
    }
    line.remove_prefix(start);
    auto n = std::min(line.find_first_of(" \r\t"), line.size());
    auto token = line.substr(0, n);
    line.remove_prefix(n);
    return token;
}

std::optional<size_t> find(const Layout &layout, const std::string &path, bool required) {
    auto hits = layout.find(path);
    if (hits.empty() && !required) {
        return {};
    }
    if (hits.size() != 1 || layout.entries()[hits.front()].state != State::present) {
        throw Invalid(path);
    }
    return hits.front();
}

} // namespace

std::vector<Member> members(io::Reader input, bool classification, const Limits &limits) {
    poll(limits);
    limit(input.remaining() > limits.bytes);
    std::vector<Member> rows;
    auto parse = [&](View line, uint64_t n, uint64_t offset) {
        poll(limits);
        if (!offset && line.starts_with("\xef\xbb\xbf")) {
            line.remove_prefix(3);
        }
        auto id = next(line);
        if (id.empty()) {
            return;
        }
        limit(rows.size() >= limits.rows);
        try {
            stem(id);
        } catch (const std::invalid_argument &) {
            throw Invalid("image stem", n, offset);
        }
        std::optional<Label> label;
        if (classification) {
            auto value = next(line);
            if (value == "-1") {
                label = Label::negative;
            } else if (value == "0") {
                label = Label::ignore;
            } else if (value == "1" || value == "+1") {
                label = Label::positive;
            } else {
                throw Invalid("class membership", n, offset);
            }
        }
        if (!next(line).empty()) {
            throw Invalid("extra column", n, offset);
        }
        rows.push_back({std::string(id), label, n, offset});
    };
    if (!limits.chunk) {
        throw std::invalid_argument("Empty VOC input chunk");
    }
    std::array<std::byte, 32768> buffer;
    std::string partial;
    uint64_t number = 1, offset = 0;
    while (input.remaining()) {
        auto n =
            input.read(std::span(buffer).first(std::min(buffer.size(), limits.chunk)), limits.stop);
        View bytes(reinterpret_cast<const char *>(buffer.data()), n);
        while (!bytes.empty()) {
            auto end = bytes.find('\n');
            auto part = bytes.substr(0, end);
            limit(part.size() > limits.text - partial.size());
            if (end == bytes.npos) {
                partial.append(part);
                break;
            }
            if (!partial.empty()) {
                partial.append(part);
                part = partial;
            }
            parse(part, number++, offset);
            offset += part.size() + 1;
            partial.clear();
            bytes.remove_prefix(end + 1);
        }
    }
    if (!partial.empty()) {
        parse(partial, number, offset);
    }
    return rows;
}

std::string members(std::span<const Member> rows, bool classification, const Limits &limits) {
    poll(limits);
    limit(rows.size() > limits.rows);
    std::string out;
    for (auto &row : rows) {
        poll(limits);
        stem(row.stem);
        if (classification != row.label.has_value() ||
            (row.label && (*row.label < Label::negative || *row.label > Label::positive))) {
            throw Invalid("membership", row.line, row.offset);
        }
        auto suffix = row.label ? " " + std::to_string(int(*row.label)) : "";
        limit(row.stem.size() > limits.text || suffix.size() > limits.text - row.stem.size() ||
              row.stem.size() + suffix.size() >= limits.bytes - out.size());
        out += row.stem;
        out += suffix;
        out += '\n';
    }
    return out;
}

// Resolve files against the supplied inventory. A split entry alone does not establish that an
// image or a label exists.
std::vector<Files> resolve(const Layout &layout, std::span<const Member> rows, Dialect d,
                           View suffix, const Limits &limits) {
    poll(limits);
    (void)profile(d);
    limit(rows.size() > limits.rows);
    if (suffix.size() < 2 || suffix[0] != '.' || suffix.find_first_of("/\\:") != suffix.npos) {
        throw std::invalid_argument("Invalid image suffix");
    }
    std::vector<Files> files;
    files.reserve(rows.size());
    for (auto &row : rows) {
        poll(limits);
        stem(row.stem);
        if (row.label.has_value() != (d.task == Task::classification)) {
            throw Invalid("membership", row.line, row.offset);
        }
        auto &m = files.emplace_back(
            Files{*find(layout, "JPEGImages/" + row.stem + std::string(suffix), true)});
        if (d.task == Task::detection) {
            m.annotation = find(layout, "Annotations/" + row.stem + ".xml", true);
        }
        if (d.task == Task::segmentation) {
            m.classes = find(layout, "SegmentationClass/" + row.stem + ".png", true);
            m.objects = find(layout, "SegmentationObject/" + row.stem + ".png", false);
        }
    }
    return files;
}

} // namespace didpix::fmt::voc
