#include <didpix/fmt/oid.hpp>
#include "delimited.hpp"

namespace didpix::fmt::oid {

namespace {

// Headerless input is defined only for specific Open Images tables. Other column orders must be
// supplied explicitly.
Cells implicit(Kind kind) {
    if (kind == Kind::images) {
        return {"ImageID"};
    }
    if (kind == Kind::classes) {
        return {"LabelName", "DisplayName"};
    }
    throw Invalid("headerless table");
}

uint64_t emit(const Table &table, const Limits &limits, const io::Sink &sink, uint64_t *prefix) {
    delimited::Output out(limits, {}, sink, prefix);
    if (table.header) {
        out.row(table.columns);
    }
    for (auto &row : table.rows) {
        out.row(row);
    }
    return out.finish();
}

} // namespace

Scan scan(io::Reader input, Format format, const Receive &receive, const Limits &limits) {
    Scan result;
    std::optional<Columns> columns;
    if (!format.header) {
        result.columns = implicit(format.kind);
        columns.emplace(format.kind, result.columns);
    }
    delimited::scan(input, limits, {}, [&](delimited::Row cells) {
        if (!columns) {
            result.columns.assign(cells.begin(), cells.end());
            columns.emplace(format.kind, cells);
            return;
        }
        delimited::limit(result.rows >= limits.rows);
        auto fact = columns->parse(cells, result.rows);
        if (receive) {
            receive(result.rows, fact, cells);
        }
        ++result.rows;
    });
    if (!columns) {
        throw Invalid("missing header");
    }
    return result;
}

Table read(io::Reader input, Format format, const Limits &limits) {
    Table t{format.kind, {}, {}, format.header};
    auto result = scan(
        input, format,
        [&](size_t, const Fact &, auto row) { t.rows.emplace_back(row.begin(), row.end()); },
        limits);
    t.columns = std::move(result.columns);
    return t;
}

Evidence probe(io::Reader input, Kind kind, ResourceKey source, const Limits &limits) {
    struct Complete {};

    auto signal = Signal::missing;
    bool partial = input.remaining() > limits.bytes;
    try {
        delimited::scan(input.window({input.tell(), std::min(input.remaining(), limits.bytes)}),
                        limits, {}, [&](auto row) {
                            (void)Columns(kind, row);
                            throw Complete{};
                        });
    } catch (const Complete &) {
        signal = Signal::structure;
    } catch (const std::invalid_argument &) {
        if (!partial) {
            signal = Signal::contradicts;
        }
    }
    return {profile(kind).key, signal, source.id, 0, "Open Images V7 column names"};
}

Export check(Table table, ExportKey key, std::span<const Finding> findings,
             std::span<const Finding> decisions, const Limits &limits) {
    delimited::poll(limits.stop);
    if (key.target != profile(table.kind).key ||
        (!table.header && implicit(table.kind) != table.columns)) {
        throw Invalid("target profile or columns");
    }
    delimited::limit(table.rows.size() > limits.rows || table.columns.size() > limits.columns);
    Columns c(table.kind, table.columns);
    for (size_t i = 0; i < table.rows.size(); ++i) {
        delimited::poll(limits.stop);
        (void)c.parse(table.rows[i], i);
    }
    (void)emit(table, limits, {}, nullptr);
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = limits.stop});
    return Export(std::move(table), std::move(plan), limits);
}

uint64_t Export::write(const ExportKey &current, const io::Sink &sink, uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    if (!sink) {
        throw Invalid("missing destination");
    }
    plan_.require(current);
    return emit(table_, limits_, sink, accepted);
}

} // namespace didpix::fmt::oid
