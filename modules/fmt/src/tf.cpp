#include "tf.hpp"
namespace didpix::fmt::tf {
Invalid::Invalid(std::string key, std::optional<size_t> index)
    : std::invalid_argument("Invalid TensorFlow " + key), field(std::move(key)), step(index) {}
record::Summary scan(io::Reader input, record::Compression codec, Kind kind, const Receive &receive,
                     const Limits &l) {
    detail::kind(kind);
    return record::scan(
        input, codec,
        [&](auto &frame, auto payload) {
            auto example = read(payload, kind, l);
            if (receive) {
                receive(frame, std::move(example));
            }
        },
        l.shard);
}
namespace {
record::Summary emit(const std::vector<Example> &rows, record::Compression codec, const Limits &l,
                     const io::Sink &sink, uint64_t *accepted) {
    if (!l.chunk) {
        throw Invalid("chunk");
    }
    record::Writer out(
        [&](auto bytes) {
            while (!bytes.empty()) {
                detail::poll(l);
                auto piece = bytes.first(std::min(bytes.size(), l.chunk));
                if (sink) {
                    sink(piece);
                }
                if (accepted) {
                    *accepted += piece.size();
                }
                bytes = bytes.subspan(piece.size());
            }
        },
        codec, l.shard);
    for (auto &row : rows) {
        auto payload = encode(row, l);
        out.add(std::as_bytes(std::span(payload)));
    }
    return out.finish();
}
} // namespace
Export check(std::vector<Example> rows, const Schema &schema, record::Compression codec,
             ExportKey key, std::span<const Finding> findings, std::span<const Finding> decisions,
             const Limits &l) {
    detail::poll(l);
    detail::limit(rows.size() > l.shard.records);
    if (key.target != profile(schema).key || key.mapping != schema.label_map) {
        throw Invalid("export schema or label map");
    }
    for (auto &row : rows) {
        (void)tf::bind(row, schema, l);
    }
    (void)emit(rows, codec, l, {}, nullptr);
    auto plan = fmt::check(std::move(key), findings, decisions, true, 32, {.stop = l.shard.stop});
    return Export(std::move(rows), std::move(plan), codec, l);
}
record::Summary Export::write(const ExportKey &current, const io::Sink &sink,
                              uint64_t *accepted) const {
    if (accepted) {
        *accepted = 0;
    }
    plan_.require(current);
    if (!sink) {
        throw Invalid("missing destination");
    }
    return emit(rows_, codec_, limits_, sink, accepted);
}
} // namespace didpix::fmt::tf
