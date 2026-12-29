#include "custom.hpp"
#include <algorithm>

namespace didpix::fmt::custom {

using namespace detail;

Invalid::Invalid(std::string key, std::optional<size_t> index)
    : std::invalid_argument("Invalid mapping " + key), field(std::move(key)), row(index) {}

namespace {

rapidjson::Pointer selector(const std::string &path, const Limits &limits, size_t &expansion) {
    if (!path.starts_with('/') || path.find('\0') != path.npos) {
        throw Invalid("JSON pointer");
    }
    rapidjson::Pointer ptr(path.data(), path.size());
    if (!ptr.IsValid()) {
        throw Invalid("JSON pointer");
    }
    limit(ptr.GetTokenCount() > std::min<size_t>(limits.depth, 128));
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
            limit(t.index >= limits.expansion - expansion);
            expansion += size_t(t.index) + 1;
        }
    }
    return ptr;
}

void vocabulary(Program &program, const Limits &limits) {
    std::map<Text, size_t> indices;
    auto &labels = program.spec.vocabulary;
    limit(labels.size() > limits.values);
    for (size_t i = 0; i < labels.size(); ++i) {
        poll(limits);
        auto &id = labels[i].id;
        limit(id.size() > limits.field);
        if (id.empty() || !indices.emplace(id, i).second) {
            throw Invalid("vocabulary key");
        }
        program.labels.insert(id);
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

void validate_field(const Field &field) {
    if ((field.role == Role::geometry) != (field.order != Order::none) ||
        (field.role == Role::geometry && (field.type != Type::numbers || field.units.empty()))) {
        throw Invalid("geometry contract");
    }
    if (field.role == Role::label && field.type != Type::text && field.type != Type::labels) {
        throw Invalid("label type");
    }
    if (field.role == Role::sample || field.role == Role::track || field.role == Role::object ||
        field.role == Role::space) {
        if (field.space.empty() ||
            (field.type != Type::text && field.type != Type::id && field.type != Type::integer)) {
            throw Invalid("identity namespace");
        }
    }
}

void validate_destinations(const Spec &spec, const std::vector<rapidjson::Pointer> &outputs,
                           const std::set<Text> &writers) {
    // Each parent is either an array or an object. Reject ambiguous
    // writes now, before data-dependent pointer creation can coerce it.
    std::map<Text, bool> containers;
    size_t writer = 0;
    for (auto &field : spec.fields) {
        auto &out = target(field);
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

} // namespace

Program::Program(Spec s, const Limits &limits) : spec(std::move(s)) {
    poll(limits);
    limit(spec.fields.size() > limits.columns);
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
        auto &field = spec.fields[i];
        limit(field.input.size() > limits.field || target(field).size() > limits.field);
        if (field.name.empty() || field.input.empty() || !fields.emplace(field.name, i).second ||
            field.type < Type::boolean || field.type > Type::numbers ||
            field.role < Role::attribute || field.role > Role::object ||
            field.order < Order::none || field.order > Order::xyz) {
            throw Invalid("field");
        }
        validate_field(field);
        if (!readers.insert(field.input).second) {
            invertible = false;
        }
        if (!csv) {
            inputs.push_back(selector(field.input, limits, input_cost));
        }
        auto &out = target(field);
        if (out.empty()) {
            invertible = false;
            continue;
        }
        if (!writers.insert(out).second) {
            throw Invalid("duplicate destination");
        }
        if (!csv) {
            outputs.push_back(selector(out, limits, output_cost));
        }
    }
    if (!csv) {
        validate_destinations(spec, outputs, writers);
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
    vocabulary(*this, limits);
}

Mapping::Mapping(Spec spec, const Limits &limits)
    : program_(std::make_shared<const Program>(std::move(spec), limits)) {}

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
    Profile result{{"didpix.mapping", "1", formats[size_t(spec.format)], spec.name, "typed"},
                   "declared per field",
                   "explicit order"};
    for (auto &op : result.operations) {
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
            result.operations[size_t(op)].status = Status::unsupported;
            result.operations[size_t(op)].reason = "Mapping is read-only";
        }
    }
    return result;
}

void Scan::add(Row row) {
    poll(limits);
    limit(count >= limits.rows);
    validate(row, p, count, limits);
    if (receive) {
        receive(count, std::move(row));
    }
    ++count;
}

size_t scan(io::Reader input, const Mapping &mapping, const Receive &receive,
            const Limits &limits) {
    poll(limits);
    limit(input.remaining() > limits.bytes);
    if (!limits.chunk) {
        throw Invalid("chunk");
    }
    Scan scan{Program::get(mapping), receive, limits};
    if (tabular(mapping.spec().format)) {
        csv(input, scan);
    } else {
        json(input, scan);
    }
    poll(limits);
    return scan.count;
}

std::vector<Row> read(io::Reader input, const Mapping &mapping, const Limits &limits) {
    std::vector<Row> output;
    (void)scan(
        input, mapping, [&](size_t, Row &&row) { output.push_back(std::move(row)); }, limits);
    return output;
}

namespace {

uint64_t emit(std::span<const Row> rows, Destination dest) {
    if (!dest.limits.chunk) {
        throw Invalid("chunk");
    }
    return tabular(dest.p.spec.format) ? csv(rows, dest) : json(rows, dest);
}

} // namespace

Export check(std::vector<Row> rows, Mapping m, ExportKey key, std::span<const Finding> findings,
             std::span<const Finding> decisions, const Limits &limits) {
    poll(limits);
    limit(rows.size() > limits.rows);
    if (!m.invertible() || key.mapping != m.spec().revision || key.target != profile(m).key) {
        throw Invalid("reverse mapping");
    }
    auto &p = Program::get(m);
    for (size_t i = 0; i < rows.size(); ++i) {
        validate(rows[i], p, i, limits);
    }
    (void)emit(rows, {p, limits, {}, nullptr});
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = limits.stop});
    return Export(std::move(rows), std::move(m), std::move(plan), limits);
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
