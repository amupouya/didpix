#pragma once
/// @file
/// @brief Explicit, revision-checked human decisions within one document.
#include <didpix/apps/autolabel/inbox.hpp>

namespace didpix::apps::autolabel {
struct Choice {
    Id id;
    ann::Resolution decision;
    std::optional<ann::Record> correction = {};
    std::vector<ann::Intersection> overlaps = {};
    bool resume_deferred = false;
    bool allow_loss = false;
};

struct Document {
    uint64_t dataset, id;
    ann::Document &records;
    /// Return the unchanged panoptic layer for this source, excluding replaced records.
    std::function<std::vector<ann::Attachment>(const Source &, std::span<const ann::ObjectId>)>
        layer = {};
    size_t max_runs = 1u << 20;
};

enum class Issue { missing, foreign, stale, locked, duplicate, unresolved, invalid, limit };

struct Conflict {
    Id id;
    Issue reason;
    std::string detail;
};

/// The immutable edit pins the before/after records. Its answers retain original candidates.
/// Reuse ann::Document::publish for undo/redo without invoking a model.
class Preview {
public:
    [[nodiscard]] const ann::Edit *edit() const & noexcept { return edit_ ? &*edit_ : nullptr; }

    const ann::Edit *edit() const && = delete;

    [[nodiscard]] std::span<const Conflict> conflicts() const & noexcept { return conflicts_; }

    std::span<const Conflict> conflicts() const && = delete;

    [[nodiscard]] std::span<const Ticket> sources() const & noexcept { return sources_; }

    std::span<const Ticket> sources() const && = delete;
    void apply(Document doc, const Live &live, std::stop_token stop = {}) const;

private:
    friend Preview preview(const Inbox &, Document, uint64_t, std::vector<Choice>, const Live &,
                           std::stop_token);
    std::optional<ann::Edit> edit_;
    std::vector<Conflict> conflicts_;
    std::vector<Ticket> sources_;
};

[[nodiscard]] Preview preview(const Inbox &inbox, Document document, uint64_t head,
                              std::vector<Choice> choices, const Live &live,
                              std::stop_token stop = {});
[[nodiscard]] ann::Disposition disposition(const Evidence &item, const ann::Document &doc);
} // namespace didpix::apps::autolabel
