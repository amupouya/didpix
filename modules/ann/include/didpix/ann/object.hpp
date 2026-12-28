#pragma once

/// @file
/// @brief Annotation identity, semantic labels and document-local object relationships.

#include <didpix/ann/attr.hpp>
#include <didpix/ann/schema.hpp>

namespace didpix::ann {

/// Object identities are scoped to one annotation document.
using ObjectId = std::uint64_t;

/// A sample can carry classification labels without any spatial attachment.
using SampleId = std::uint64_t;

struct ObjectKey {
    ObjectId id;
    std::uint64_t version;
    auto operator<=>(const ObjectKey &) const = default;
};

/// Preserve how an object entered the document independently of its current layer.
enum class Origin : std::uint8_t { human, imported, synthetic, inferred };

/// Keep suggestions and reference results separate from accepted annotations.
enum class Layer : std::uint8_t { annotation, suggestion, reference };

/// The entity described by the label, from a whole sample to an individual part.
enum class Subject : std::uint8_t { sample, instance, part, group, region };

/// Owned assignments remain valid independently of input spans.
struct Attribute {
    FieldId field;
    std::vector<Value> values;
};

/// A class assignment and the attributes belonging to that assignment.
struct Label {
    ClassId id;
    std::vector<Attribute> attributes = {};
    bool uncertain = false;
    std::optional<double> confidence = {};
};

/// Identity is scoped by the caller's document. A sample classification
/// does not require an attachment. Track and shape IDs live with their owners.
struct Object {
    ObjectKey key;
    SampleId sample;
    SchemaVersion schema;
    std::vector<Label> labels;
    Subject subject = Subject::instance;
    Origin origin = Origin::human;
    Layer layer = Layer::annotation;
    bool crowd = false;
    std::optional<ObjectKey> source = {};
};

/// The new ID must also be unused in the destination document.
[[nodiscard]] Object clone(const Object &source, ObjectId id);

/// Check a single object against its exact schema version. The supplied
/// attribute budget applies independently to each class assignment.
void validate(const Object &object, const Schema &schema, AttrBudget budget,
              const std::stop_token &stop = {});

/// Parts and membership form a hierarchy. Directed predicates may form cycles.
enum class RelationKind : std::uint8_t { part, member, directed };

/// From child to parent for part and member. Directed edges can carry a
/// caller-defined predicate and may form cycles. No self references.
struct Relation {
    ObjectId from, to;
    RelationKind kind;
    std::uint64_t predicate = 0;
    auto operator<=>(const Relation &) const = default;
};

/// Reference-only graph check. IDs need not be sorted. Endpoints must
/// exist in this exact set. Part and membership share one acyclic hierarchy.
void validate_relations(std::span<const ObjectId> ids, std::span<const Relation> edges,
                        const std::stop_token &stop = {});

} // namespace didpix::ann
