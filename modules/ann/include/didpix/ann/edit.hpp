#pragma once

#include <didpix/ann/attr.hpp>
#include <didpix/ann/schema.hpp>
#include <didpix/ann/object.hpp>
#include <didpix/ann/shape.hpp>
#include <didpix/ann/visibility.hpp>
#include <didpix/ann/track.hpp>
#include <didpix/ann/coverage.hpp>
#include <didpix/ann/policy.hpp>
#include <didpix/ann/proposal.hpp>
#include <didpix/ann/review.hpp>
#include <didpix/mask/edit.hpp>
#include <didpix/mask/tiles.hpp>
#include <didpix/mask/components.hpp>
#include <map>
#include <memory>
#include <stdexcept>

namespace didpix::ann {

/// Validate once at attachment time. Source metadata may expire afterwards.
class BoundShape {
public:
    BoundShape(Attachment value, const ShapeSource &source, bool allow_outside = false);
    [[nodiscard]] const Attachment &get() const & noexcept { return *value_; }
    const Attachment &get() const && = delete;

    /// Read the old and new extents from a Difference to invalidate a viewport.
    /// Spatial attachments require projection in their original source space.
    [[nodiscard]] auto extent() const { return bounds(value_->geometry); }

private:
    std::shared_ptr<const Attachment> value_;
};

/// Supply immutable track and view snapshots. Outgoing edges belong to
/// this record. A correction carries the previous review log into a draft.
struct Record {
    Object object;
    std::vector<BoundShape> shapes = {};
    std::vector<Relation> links = {};
    std::shared_ptr<const Track> track = {};
    std::shared_ptr<const Views> views = {};
    std::optional<Review> review = {};
    bool locked = false;
};

/// Missing expected version means create. Missing replacement means delete.
/// Negative overlap facts are aligned with the document's protected scopes.
struct Change {
    ObjectId id;
    std::optional<std::uint64_t> expected;
    std::optional<Record> replacement;
    bool allow_loss = false;
    std::vector<Intersection> overlaps = {};
    std::optional<Decision> policy = {};
};

struct Answer {
    std::uint64_t proposal;
    Context current;
    Resolution decision;
    std::optional<ObjectId> result = {};
};

struct Batch {
    std::uint64_t head;
    std::string reason;
    std::vector<Change> changes = {};
    std::vector<Answer> answers = {};
};

struct EditLimits {
    AttrBudget attributes;
    std::size_t records, relations, bytes;
};

struct Difference {
    ObjectId id;
    std::shared_ptr<const Record> before, after;
    std::optional<Decision> policy;
};

struct ProposalChange {
    std::uint64_t id;
    std::shared_ptr<const Proposal> before, after;
};

struct Stroke {
    ObjectId id;
    mask::Patch patch;
    mask::TileBudget budget;
};

class Conflict : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// Prepared, document-specific, reversible gesture. Inspect it before
/// publishing. The same immutable records provide field and bounds diffs.
class Edit {
public:
    [[nodiscard]] std::uint64_t base() const noexcept { return head_; }
    [[nodiscard]] std::string_view reason() const & noexcept { return reason_; }
    std::string_view reason() const && = delete;
    [[nodiscard]] std::span<const Difference> changes() const & noexcept { return changes_; }
    std::span<const Difference> changes() const && = delete;
    [[nodiscard]] std::span<const ProposalChange> answers() const & noexcept { return answers_; }
    std::span<const ProposalChange> answers() const && = delete;
    [[nodiscard]] const Stroke *stroke() const & noexcept { return stroke_ ? &*stroke_ : nullptr; }
    const Stroke *stroke() const && = delete;

    /// Conservative logical byte charge, including indirectly retained payloads.
    [[nodiscard]] std::size_t bytes() const noexcept { return bytes_; }

private:
    friend class Document;
    Edit() = default;
    void charge(std::size_t limit);
    std::shared_ptr<const int> owner_;
    std::uint64_t head_ = 0;
    std::string reason_;
    std::vector<Difference> changes_;
    std::vector<ProposalChange> answers_;
    std::optional<Stroke> stroke_;
    std::size_t bytes_ = 0;
};

enum class Direction : std::uint8_t { apply, undo, redo };

/// A single-writer in-memory document. Persisted versions belong to the
/// caller. Views into records expire upon publication unless separately pinned.
class Document {
public:
    Document(std::shared_ptr<const Schema> schema, std::uint64_t head, EditLimits limits,
             std::vector<Record> records = {}, std::vector<Proposal> proposals = {},
             std::vector<Coverage> protected_scopes = {},
             std::map<ObjectId, mask::Tiles> masks = {});
    Document(const Document &) = delete;
    Document &operator=(const Document &) = delete;
    Document(Document &&) = default;
    [[nodiscard]] std::uint64_t head() const noexcept { return head_; }
    [[nodiscard]] const Record *find(ObjectId id) const & noexcept;
    const Record *find(ObjectId) const && = delete;
    [[nodiscard]] const Proposal &proposal(std::uint64_t id) const &;
    const Proposal &proposal(std::uint64_t) const && = delete;
    [[nodiscard]] const mask::Tiles &mask(ObjectId id) const &;
    const mask::Tiles &mask(ObjectId) const && = delete;
    [[nodiscard]] Edit preview(Batch batch, const std::stop_token &stop = {}) const;

    /// Record one decision per selected object without revising geometry
    /// or resetting approval. The document head still advances on publication.
    [[nodiscard]] Edit review(std::uint64_t head, std::vector<ReviewEvent> events,
                              const std::stop_token &stop = {}) const;

    /// One stroke targets one tiled layer. Supply the corresponding
    /// replacement revision in the batch, together with any related edits.
    [[nodiscard]] Edit paint(Batch batch, ObjectId id, const mask::Runs &ink, mask::Ink action,
                             mask::TileBudget budget, const std::stop_token &stop = {}) const;

    /// Undo and redo require an exact current head and matching record handles.
    void publish(const Edit &edit, std::uint64_t expected, Direction direction = Direction::apply,
                 const std::stop_token &stop = {});

private:
    void check(const Record &record, std::span<const Intersection> overlaps,
               const std::stop_token &stop) const;
    void graph(std::span<const Difference> changes, const std::stop_token &stop) const;
    std::shared_ptr<const int> owner_ = std::make_shared<const int>(0);
    std::shared_ptr<const Schema> schema_;
    std::uint64_t head_;
    EditLimits limits_;
    std::map<ObjectId, std::shared_ptr<const Record>> records_;
    std::map<std::uint64_t, std::shared_ptr<const Proposal>> proposals_;
    std::vector<Coverage> scopes_;
    std::map<ObjectId, mask::Tiles> masks_;
};

/// Operate on sparse masks only. Return deterministic components or a
/// bounded union. The caller chooses identities in the subsequent batch.
[[nodiscard]] mask::Labels split(const Region &source, mask::Connectivity connectivity,
                                 mask::LabelBudget budget, const std::stop_token &stop = {});
[[nodiscard]] mask::Runs merge(const Region &a, const Region &b, std::size_t max_runs,
                               const std::stop_token &stop = {});

} // namespace didpix::ann
