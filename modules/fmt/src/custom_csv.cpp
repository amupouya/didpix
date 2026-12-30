#include "custom.hpp"
#include "delimited.hpp"
#include <charconv>
#include <unordered_set>

namespace didpix::fmt::custom::detail {

namespace {

template <class T>
T number(Text text, const Field &f, size_t row) {
    T v;
    auto end = text.data() + text.size();
    auto r = std::from_chars(text.data(), end, v);
    if (r.ec != std::errc{} || r.ptr != end) {
        throw Invalid(f.name, row);
    }
    return v;
}

// Interpret the configured presence markers before converting the cell to its declared type. An
// empty string may itself be data.
Cell decode(const std::string &value, const Field &f, const Scan &scan) {
    auto &spec = scan.p.spec;
    if (value == spec.null) {
        return Presence::null;
    }
    if (value == spec.unknown) {
        return Presence::unknown;
    }
    if (value == spec.missing) {
        return Presence::absent;
    }
    switch (f.type) {
    case Type::text:
        return value;
    case Type::integer:
        return number<int64_t>(value, f, scan.count);
    case Type::id:
        return number<uint64_t>(value, f, scan.count);
    case Type::real:
        return number<double>(value, f, scan.count);
    case Type::boolean:
        if (value == "true") {
            return true;
        }
        if (value == "false") {
            return false;
        }
        throw Invalid(f.name, scan.count);
    default:
        return parse_array(value, f.type, scan.limits);
    }
}

template <class T>
std::string decimal(T v) {
    char data[64];
    auto end = std::to_chars(data, data + sizeof(data), v);
    if (end.ec != std::errc{}) {
        throw Invalid("number");
    }
    return {data, end.ptr};
}

std::string encode(const Cell &c, const Spec &spec) {
    if (auto p = std::get_if<Presence>(&c)) {
        return *p == Presence::absent    ? spec.missing
               : *p == Presence::unknown ? spec.unknown
                                         : spec.null;
    }
    std::string text;
    if (auto v = std::get_if<bool>(&c)) {
        text = *v ? "true" : "false";
    } else if (auto v = std::get_if<double>(&c)) {
        text = decimal(*v);
    } else if (auto v = std::get_if<int64_t>(&c)) {
        text = decimal(*v);
    } else if (auto v = std::get_if<uint64_t>(&c)) {
        text = decimal(*v);
    } else if (auto v = std::get_if<std::string>(&c)) {
        text = *v;
    } else {
        text = array(c);
    }
    if (text == spec.missing || text == spec.unknown || text == spec.null) {
        throw Invalid("reserved token collision");
    }
    return text;
}

} // namespace

void csv(io::Reader input, Scan &scan) {
    auto &spec = scan.p.spec;
    std::vector<size_t> columns;
    std::vector<std::pair<size_t, std::string>> extra;
    size_t width = 0;
    delimited::scan(input, scan.limits, {spec.delimiter, spec.quote}, [&](delimited::Row cells) {
        if (!width) {
            std::map<Text, size_t> index;
            width = cells.size();
            for (size_t i = 0; i < width; ++i) {
                if (cells[i].empty() || !index.emplace(cells[i], i).second) {
                    throw Invalid("duplicate or empty header");
                }
            }
            std::vector<bool> used(width);
            for (auto &f : spec.fields) {
                auto it = index.find(f.input);
                if (it == index.end()) {
                    if (f.required) {
                        throw Invalid(f.name);
                    }
                    columns.push_back(width);
                } else {
                    columns.push_back(it->second);
                    used[it->second] = true;
                }
            }
            if (spec.retain) {
                for (size_t i = 0; i < width; ++i) {
                    if (!used[i]) {
                        extra.emplace_back(i, cells[i]);
                    }
                }
            }
            return;
        }
        limit(scan.count >= scan.limits.rows);
        if (cells.size() != width) {
            throw Invalid("column count", scan.count);
        }
        Row row;
        row.cells.reserve(columns.size());
        for (size_t i = 0; i < columns.size(); ++i) {
            auto j = columns[i];
            row.cells.push_back(j == width ? Cell{Presence::absent}
                                           : decode(cells[j], spec.fields[i], scan));
        }
        for (auto &[i, name] : extra) {
            row.extra.emplace_back(name, cells[i]);
        }
        scan.add(std::move(row));
    });
    if (!width) {
        throw Invalid("missing header");
    }
}

uint64_t csv(std::span<const Row> rows, Destination dest) {
    auto &spec = dest.p.spec;
    delimited::Output out(dest.limits, {spec.delimiter, spec.quote}, dest.sink, dest.accepted);
    Strings header;
    const auto extras = rows.empty() ? 0 : rows.front().extra.size();
    header.reserve(spec.fields.size() + extras);
    for (auto &f : spec.fields) {
        header.push_back(target(f));
    }
    if (extras) {
        // Borrow names from the immutable mapping and first row, not the output buffer.
        std::unordered_set<Text> names;
        names.reserve(spec.fields.size() + extras);
        for (const auto &field : spec.fields) {
            names.insert(target(field));
        }
        for (auto &[key, v] : rows.front().extra) {
            if (key.empty() || !names.insert(key).second) {
                throw Invalid("extension header");
            }
            header.push_back(key);
        }
    }
    out.row(header);
    Strings cells;
    cells.reserve(header.size());
    for (auto &row : rows) {
        cells.clear();
        for (auto &c : row.cells) {
            cells.push_back(encode(c, spec));
        }
        for (auto &[name, v] : row.extra) {
            if (cells.size() >= header.size() || header[cells.size()] != name) {
                throw Invalid("extension columns");
            }
            cells.push_back(v);
        }
        if (cells.size() != header.size()) {
            throw Invalid("extension count");
        }
        out.row(cells);
    }
    return out.finish();
}

} // namespace didpix::fmt::custom::detail
