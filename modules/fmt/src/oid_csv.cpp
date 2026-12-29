#include <didpix/fmt/oid.hpp>
#include "delimited.hpp"

namespace didpix::fmt::oid {
namespace {
Cells implicit(Kind kind) {
    if (kind == Kind::images) {
        return {"ImageID"};
    }
    if (kind == Kind::classes) {
        return {"LabelName", "DisplayName"};
    }
    throw Invalid("headerless table");
}
uint64_t emit(const Table &t, const Limits &l, const io::Sink &sink, uint64_t *prefix) {
    delimited::Output out(l, {}, sink, prefix);
    if (t.header) {
        out.row(t.columns);
    }
    for (auto &row : t.rows) {
        out.row(row);
    }
    return out.finish();
}
} // namespace
Scan scan(io::Reader input, Format format, const Receive &receive, const Limits &l) {
    Scan result;
    std::optional<Columns> columns;
    if (!format.header) {
        result.columns = implicit(format.kind);
        columns.emplace(format.kind, result.columns);
    }
    delimited::scan(input, l, {}, [&](delimited::Row cells) {
        if (!columns) {
            result.columns.assign(cells.begin(), cells.end());
            columns.emplace(format.kind, cells);
            return;
        }
        delimited::limit(result.rows >= l.rows);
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
Table read(io::Reader input, Format format, const Limits &l) {
    Table t{format.kind, {}, {}, format.header};
    auto result = scan(
        input, format,
        [&](size_t, const Fact &, auto row) { t.rows.emplace_back(row.begin(), row.end()); }, l);
    t.columns = std::move(result.columns);
    return t;
}
Evidence probe(io::Reader input, Kind kind, ResourceKey source, const Limits &l) {
    struct Complete {};
    auto signal = Signal::missing;
    bool partial = input.remaining() > l.bytes;
    try {
        delimited::scan(input.window({input.tell(), std::min(input.remaining(), l.bytes)}), l, {},
                        [&](auto row) {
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
Export check(Table t, ExportKey key, std::span<const Finding> findings,
             std::span<const Finding> decisions, const Limits &l) {
    delimited::poll(l.stop);
    if (key.target != profile(t.kind).key || (!t.header && implicit(t.kind) != t.columns)) {
        throw Invalid("target profile or columns");
    }
    delimited::limit(t.rows.size() > l.rows || t.columns.size() > l.columns);
    Columns c(t.kind, t.columns);
    for (size_t i = 0; i < t.rows.size(); ++i) {
        delimited::poll(l.stop);
        (void)c.parse(t.rows[i], i);
    }
    (void)emit(t, l, {}, nullptr);
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = l.stop});
    return Export(std::move(t), std::move(plan), l);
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
