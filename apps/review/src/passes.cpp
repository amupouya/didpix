#include <didpix/apps/review/passes.hpp>
#include <algorithm>

namespace didpix::apps::review {

Passes::Passes(data::Ref sample, data::Version document, std::span<const ann::Opinion> input,
               std::optional<ann::Opinion> reference, data::Limits limits)
    : sample_(sample), document_(document), reference_(reference) {
    limits.check(input.size());
    limits.emit(input.size());
    size_t bytes = 0;
    limits.charge(bytes, input.size(), sizeof(ann::Opinion) + sizeof(data::Id) + sizeof(ann::Vote));
    std::vector<data::Id> authors;
    authors.reserve(input.size());
    for (auto &opinion : input) {
        limits.check();
        if (reference && reference->pass == opinion.pass) {
            throw std::invalid_argument("Reference reused as vote");
        }
        authors.push_back(opinion.author);
    }
    std::ranges::sort(authors);
    if (std::ranges::adjacent_find(authors) != authors.end()) {
        throw std::invalid_argument("Repeated reviewer");
    }
    consensus_ = ann::compare(input, reference);
    originals_.assign(input.begin(), input.end());
}

bool Passes::disputed(size_t minimum) const noexcept {
    return originals_.size() < minimum || consensus_.conflict ||
           consensus_.agrees_with_reference == false;
}

ann::Adjudication Passes::decide(ann::ReviewEvent event, data::Id selected) const {
    for (auto &opinion : originals_) {
        if (opinion.author == event.author || opinion.pass == event.pass) {
            throw std::invalid_argument("Adjudication must be independent");
        }
        if (opinion.pass == selected && event.evidence != opinion.evidence) {
            throw std::invalid_argument("Adjudication cites another pass");
        }
    }
    return ann::adjudicate(originals_, std::move(event), selected);
}

} // namespace didpix::apps::review
