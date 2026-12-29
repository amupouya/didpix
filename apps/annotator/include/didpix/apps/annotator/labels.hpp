#pragma once

/// @file
/// @brief Author schema-checked classes and explicit coverage without inferring negatives.

#include <didpix/ann/coverage.hpp>
#include <didpix/ann/edit.hpp>

namespace didpix::apps::annotator {

/// A policy decision must address a class on the proposed object, or on
/// the current object for deletion. Document preview checks the action.
void check_policy(const ann::Document &document, const ann::Batch &batch);

/// Create a human annotation with versioned labels and per-class attributes.
[[nodiscard]] ann::Object label(const ann::Schema &schema, ann::SampleId sample, ann::ObjectId id,
                                std::vector<ann::Label> labels,
                                ann::Subject subject = ann::Subject::sample,
                                ann::AttrBudget budget = {128, 4096, 4096, 1u << 20, 128});
/// A class shortcut resolves through the current vocabulary, including aliases.
/// Positions start at one. Empty or stale slots never select another class.
[[nodiscard]] ann::ClassId favorite(const ann::Schema &schema,
                                    std::span<const std::string_view> names, unsigned slot);

struct Examination {
    ann::Coverage coverage;
    ann::Eligibility negative;
};

/// Change only the selected scope. Explicit negative intent requires
/// exhaustive evidence. File presence and uncertainty remain independent.
[[nodiscard]] Examination examine(ann::Coverage scope, ann::Examination state,
                                  const ann::Schema &schema,
                                  std::span<const ann::Fact> evidence = {}, bool exhaustive = false,
                                  std::stop_token stop = {});

} // namespace didpix::apps::annotator
