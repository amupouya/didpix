#include "openlabel.hpp"
#include <algorithm>
namespace didpix::fmt::openlabel {
using namespace detail;
Invalid::Invalid(std::string key)
    : std::invalid_argument("Invalid OpenLABEL " + key), field(std::move(key)) {}
Profile profile() {
    Profile p{{"asam.openlabel", "1.0.0", "json", "multisensor", "annotations"},
              "declared coordinates, radians",
              "inclusive frame intervals, quaternion xyzw"};
    for (auto &o : p.operations) {
        o = {Status::partial,
             "Unsupported geometric encodings and non-spatial elements remain wire evidence.",
             "OpenLABEL 1.0.0 Draft 7 schema, tests/openlabel.cpp",
             {"metadata", "resources", "ontologies", "streams", "coordinate_systems", "frames",
              "objects", "actions", "events", "contexts", "relations", "tags"},
             {"schema_version"}};
    }
    return p;
}
std::pair<Id, Id> Interval::half_open() const {
    if (last < first) {
        throw Invalid("reversed interval");
    }
    if (last == UINT64_MAX) {
        throw std::overflow_error("OpenLABEL interval endpoint");
    }
    return {first, last + 1};
}
std::vector<Named> detail::named(const J *object) {
    std::vector<Named> out;
    fields(object, [&](std::string name, const J &value) {
        out.push_back({std::move(name), json::dump(value)});
    });
    return out;
}
Document read(io::Reader input, const Limits &l) {
    poll(l);
    limit(input.remaining() > l.bytes);
    if (!input.remaining()) {
        throw Invalid("empty document");
    }
    auto index = std::make_shared<Index>();
    index->bytes.resize(size_t(input.remaining()));
    input.exact(std::as_writable_bytes(std::span(index->bytes)), l.stop);
    auto doc = json::parse(index->bytes, budget(l));
    auto &root = get(doc, "openlabel");
    auto &meta = get(root, "metadata");
    if (text(meta, "schema_version", true) != "1.0.0") {
        throw Invalid("schema version");
    }
    validate_schema(doc);
    poll(l);
    auto &out = index->evidence;
    out.metadata = json::dump(meta);
    out.ontologies = named(member(root, "ontologies"));
    out.resources = named(member(root, "resources"));
    out.streams = named(member(root, "streams"));
    coordinates(root, *index, l);
    elements(root, *index, l);
    poll(l);
    return Document(std::move(index));
}
Text Document::json() const & {
    return index_->bytes;
}
const Evidence &Document::evidence() const & {
    return index_->evidence;
}
std::optional<size_t> Document::find(const Ref &ref) const {
    auto it = index_->refs.find(ref);
    if (it == index_->refs.end()) {
        return {};
    }
    return it->second;
}
} // namespace didpix::fmt::openlabel
