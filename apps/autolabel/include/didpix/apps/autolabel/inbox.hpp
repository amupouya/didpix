#pragma once
/// @file
/// @brief Single-writer admission, bounded retention and stable proposal pages.
#include <didpix/apps/autolabel/evidence.hpp>
#include <map>

namespace didpix::apps::autolabel {
struct Id {
    uint64_t dataset, document, proposal;
    auto operator<=>(const Id &) const = default;
};
enum class Admission { received, stale, duplicate, incomplete, conflict, full };

struct Receipt {
    Admission state;
    std::vector<Id> admitted = {}, rejected = {}, repeated = {};
};

struct Page {
    std::vector<Id> ids;
    uint64_t cursor;
    bool more;
};

/// One active attempt per slot. The host serializes calls and supplies a rejection
/// index for the exact source revision. Retirement never changes a document.
class Inbox {
public:
    explicit Inbox(size_t items = 65536, size_t bytes = 1u << 28, size_t slots = 4096);
    void open(Ticket ticket);
    void close(uint64_t slot);
    [[nodiscard]] Receipt receive(Delivery delivery, const Live &live,
                                  const ann::Rejections &rejected, std::stop_token stop = {});
    [[nodiscard]] Page page(uint64_t after, size_t count) const;
    [[nodiscard]] const Evidence *find(Id id) const & noexcept;
    const Evidence *find(Id) const && = delete;
    /// Explicit host acknowledgement releases retained evidence after archival.
    bool release(Id id);

    [[nodiscard]] size_t bytes() const noexcept { return used_; }

    [[nodiscard]] size_t size() const noexcept { return entries_.size(); }

private:
    struct Pending {
        Ticket ticket;
        bool received = false;
    };

    struct Entry {
        uint64_t position;
        Evidence item;
    };

    size_t items_, bytes_, slots_, used_ = 0;
    uint64_t sequence_ = 0;
    std::map<uint64_t, Pending> pending_;
    std::map<Id, Entry> entries_;
    std::map<uint64_t, Id> order_;
};
} // namespace didpix::apps::autolabel
