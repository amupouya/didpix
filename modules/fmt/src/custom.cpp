#include "custom.hpp"
#include <algorithm>
namespace didpix::fmt::custom {
using namespace detail;
Invalid::Invalid(std::string key, std::optional<size_t> index)
    : std::invalid_argument("Invalid mapping " + key), field(std::move(key)), row(index) {}
namespace {
rapidjson::Pointer selector(const std::string &path, const Limits &l, size_t &expansion) {
    if (!path.starts_with('/') || path.find('\0') != path.npos) {
        throw Invalid("JSON pointer");
    }
    rapidjson::Pointer ptr(path.data(), path.size());
    if (!ptr.IsValid()) {
        throw Invalid("JSON pointer");
    }
    limit(ptr.GetTokenCount() > std::min<size_t>(l.depth, 128));
    for (size_t i = 0; i < ptr.GetTokenCount(); ++i) {
        auto &t = ptr.GetTokens()[i];
        Text token(t.name, t.length);
        if (token == "*" || token == "-" || token.empty()) {
            throw Invalid("unbounded selector");
        }
        if (t.index != rapidjson::kPointerInvalidIndex) {
            if (!i) {
                throw Invalid("numeric row root");
            }
            limit(t.index >= l.expansion - expansion);
            expansion += size_t(t.index) + 1;
        }
    }
    return ptr;
}
void vocabulary(Program &p, const Limits &l) {
    std::map<Text, size_t> indices;
    auto &labels = p.spec.vocabulary;
    limit(labels.size() > l.values);
    for (size_t i = 0; i < labels.size(); ++i) {
        poll(l);
        auto &id = labels[i].id;
        limit(id.size() > l.field);
        if (id.empty() || !indices.emplace(id, i).second) {
            throw Invalid("vocabulary key");
        }
        p.labels.insert(id);
    }
    // A three-state walk visits each parent edge once, even for long chains.
    std::vector<uint8_t> state(labels.size());
    std::vector<size_t> path;
    for (size_t i = 0; i < labels.size(); ++i) {
        path.clear();
        for (size_t j = i; state[j] != 2;) {
            if (state[j] == 1) {
                throw Invalid("vocabulary cycle");
            }
            path.push_back(j);
            state[j] = 1;
            if (!labels[j].parent) {
                break;
            }
            auto next = indices.find(*labels[j].parent);
            if (next == indices.end()) {
                throw Invalid("missing label parent");
            }
            j = next->second;
        }
        for (auto j : path) {
            state[j] = 2;
        }
    }
}
} // namespace
Program::Program(Spec s, const Limits &l) : spec(std::move(s)) {
    poll(l);
    limit(spec.fields.size() > l.columns);
    if (spec.name.empty() || spec.fields.empty() || spec.format < Format::csv ||
        spec.format > Format::jsonl) {
        throw Invalid("specification");
    }
    bool csv = tabular(spec.format);
    if (csv) {
        if (!spec.delimiter) {
            spec.delimiter = spec.format == Format::csv ? ',' : '\t';
        }
        if (!spec.quote || spec.quote == spec.delimiter || spec.quote == '\n' ||
            spec.quote == '\r' || spec.delimiter == '\n' || spec.delimiter == '\r' ||
            spec.null.empty() || spec.missing.empty() || spec.null == spec.missing ||
            spec.null == spec.unknown || spec.missing == spec.unknown) {
            throw Invalid("CSV dialect");
        }
    }
    if (spec.unknown.empty()) {
        throw Invalid("unknown token");
    }
    std::set<Text> writers, readers;
    size_t input_cost = 0, output_cost = 0;
    for (size_t i = 0; i < spec.fields.size(); ++i) {
        auto &f = spec.fields[i];
        limit(f.input.size() > l.field || target(f).size() > l.field);
        if (f.name.empty() || f.input.empty() || !fields.emplace(f.name, i).second ||
            f.type < Type::boolean || f.type > Type::numbers || f.role < Role::attribute ||
            f.role > Role::object || f.order < Order::none || f.order > Order::xyz) {
            throw Invalid("field");
        }
        if ((f.role == Role::geometry) != (f.order != Order::none) ||
            (f.role == Role::geometry && (f.type != Type::numbers || f.units.empty()))) {
            throw Invalid("geometry contract");
        }
        if (f.role == Role::label && f.type != Type::text && f.type != Type::labels) {
            throw Invalid("label type");
        }
        if (f.role == Role::sample || f.role == Role::track || f.role == Role::object ||
            f.role == Role::space) {
            if (f.space.empty() ||
                (f.type != Type::text && f.type != Type::id && f.type != Type::integer)) {
                throw Invalid("identity namespace");
            }
        }
        if (!readers.insert(f.input).second) {
            invertible = false;
        }
        if (!csv) {
            inputs.push_back(selector(f.input, l, input_cost));
        }
        auto &out = target(f);
        if (out.empty()) {
            invertible = false;
            continue;
        }
        if (!writers.insert(out).second) {
            throw Invalid("duplicate destination");
        }
        if (!csv) {
            outputs.push_back(selector(out, l, output_cost));
        }
    }
    if (!csv) {
        // Each parent is either an array or an object. Reject ambiguous
        // writes now, before data-dependent pointer creation can coerce it.
        std::map<Text, bool> containers;
        size_t writer = 0;
        for (auto &f : spec.fields) {
            auto &out = target(f);
            if (out.empty()) {
                continue;
            }
            const auto &ptr = outputs[writer++];
            size_t prefix = 0;
            for (size_t i = 0; i < ptr.GetTokenCount(); ++i) {
                bool array = ptr.GetTokens()[i].index != rapidjson::kPointerInvalidIndex;
                auto [it, ok] = containers.emplace(Text(out).substr(0, prefix), array);
                if (!ok && array != it->second) {
                    throw Invalid("mixed array and object destinations");
                }
                prefix = out.find('/', prefix + 1);
            }
        }
        for (Text out : writers) {
            for (auto i = out.find('/', 1); i != out.npos; i = out.find('/', i + 1)) {
                if (writers.contains(out.substr(0, i))) {
                    throw Invalid("overlapping destinations");
                }
            }
        }
    }
    std::set<size_t> seen;
    for (auto &name : spec.groups) {
        auto it = fields.find(name);
        if (it == fields.end() || !seen.insert(it->second).second) {
            throw Invalid("group key");
        }
        auto type = spec.fields[it->second].type;
        if (type != Type::text && type != Type::integer && type != Type::id) {
            throw Invalid("group key type");
        }
        groups.push_back(it->second);
    }
    vocabulary(*this, l);
}
Mapping::Mapping(Spec spec, const Limits &l)
    : program_(std::make_shared<const Program>(std::move(spec), l)) {}
const Spec &Mapping::spec() const & noexcept {
    return program_->spec;
}
bool Mapping::invertible() const noexcept {
    return program_->invertible;
}
size_t Mapping::index(Text name) const {
    auto it = program_->fields.find(name);
    if (it == program_->fields.end()) {
        throw Invalid("unknown field");
    }
    return it->second;
}
Profile profile(const Mapping &m) {
    constexpr auto formats = std::array{"csv", "tsv", "json", "jsonl"};
    auto &spec = m.spec();
    Profile p{{"didpix.mapping", "1", formats[size_t(spec.format)], spec.name, "typed"},
              "declared per field",
              "explicit order"};
    for (auto &op : p.operations) {
        op = {Status::partial,
              "Bounded row selectors only. No evaluation or wildcard expansion.",
              "DidPix mapping v1, tests/custom.cpp",
              {},
              {}};
        for (auto &f : spec.fields) {
            op.fields.push_back(f.name);
            if (f.required) {
                op.required.push_back(f.name);
            }
        }
    }
    if (!m.invertible()) {
        for (auto op : {Operation::write, Operation::round_trip}) {
            p.operations[size_t(op)].status = Status::unsupported;
            p.operations[size_t(op)].reason = "Mapping is read-only";
        }
    }
    return p;
}
void Scan::add(Row row) {
    poll(l);
    limit(count >= l.rows);
    validate(row, p, count, l);
    if (receive) {
        receive(count, std::move(row));
    }
    ++count;
}
size_t scan(io::Reader input, const Mapping &mapping, const Receive &receive, const Limits &l) {
    poll(l);
    limit(input.remaining() > l.bytes);
    if (!l.chunk) {
        throw Invalid("chunk");
    }
    Scan scan{Program::get(mapping), receive, l};
    if (tabular(mapping.spec().format)) {
        csv(input, scan);
    } else {
        json(input, scan);
    }
    poll(l);
    return scan.count;
}
std::vector<Row> read(io::Reader input, const Mapping &m, const Limits &l) {
    std::vector<Row> output;
    (void)scan(input, m, [&](size_t, Row &&row) { output.push_back(std::move(row)); }, l);
    return output;
}
namespace {
uint64_t emit(std::span<const Row> rows, Destination dest) {
    if (!dest.l.chunk) {
        throw Invalid("chunk");
    }
    return tabular(dest.p.spec.format) ? csv(rows, dest) : json(rows, dest);
}
} // namespace
Export check(std::vector<Row> rows, Mapping m, ExportKey key, std::span<const Finding> findings,
             std::span<const Finding> decisions, const Limits &l) {
    poll(l);
    limit(rows.size() > l.rows);
    if (!m.invertible() || key.mapping != m.spec().revision || key.target != profile(m).key) {
        throw Invalid("reverse mapping");
    }
    auto &p = Program::get(m);
    for (size_t i = 0; i < rows.size(); ++i) {
        validate(rows[i], p, i, l);
    }
    (void)emit(rows, {p, l, {}, nullptr});
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = l.stop});
    return Export(std::move(rows), std::move(m), std::move(plan), l);
}
uint64_t Export::write(const ExportKey &current, const io::Sink &sink, uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    if (!sink) {
        throw Invalid("destination");
    }
    plan_.require(current);
    return emit(rows_, {Program::get(mapping_), limits_, sink, accepted});
}
} // namespace didpix::fmt::custom
