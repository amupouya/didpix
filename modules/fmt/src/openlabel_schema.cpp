#include <valijson/adapters/rapidjson_adapter.hpp>
#include <valijson/schema_parser.hpp>
#include <valijson/validator.hpp>
#include "openlabel.hpp"

namespace didpix::fmt::openlabel::detail {

extern const char schema[];

namespace {

using Adapter = valijson::adapters::RapidJsonAdapter;

struct Rules {
    valijson::Schema compiled;

    Rules() {
        rapidjson::Document doc;
        doc.Parse(schema);
        if (doc.HasParseError()) {
            throw std::logic_error("OpenLABEL schema build input");
        }
        valijson::SchemaParser parser(valijson::SchemaParser::kDraft7);
        parser.populateSchema(Adapter(doc), compiled);
    }
};

} // namespace

void validate_schema(const J &root) {
    // Compile the bundled schema once. Each validation owns its own traversal state.
    static const Rules rules;
    valijson::Validator validator(valijson::Validator::kStrongTypes);
    if (!validator.validate(rules.compiled, Adapter(root), nullptr)) {
        throw Invalid("OpenLABEL 1.0.0 schema");
    }
}

} // namespace didpix::fmt::openlabel::detail
