#include <didpix/apps/review/decision.hpp>

namespace didpix::apps::review {

namespace {

void check_result(const Finding &f, const Correction &c) {
    if (c.snapshot.id != f.snapshot.id || c.snapshot.revision <= f.snapshot.revision ||
        c.sample.key != f.sample.key || c.sample.revision <= f.sample.revision ||
        c.document.id != f.document.id || c.document.revision <= f.document.revision) {
        throw std::invalid_argument("Unrelated or stale correction");
    }
    if (!c.after) {
        if (!f.before) {
            throw std::invalid_argument("Removal has no prior object");
        }
        return;
    }
    validate(*c.after);
    if (f.before &&
        (c.after->object.id != f.target.id || c.after->object.version <= f.target.version)) {
        throw std::invalid_argument("Correction requires a newer object revision");
    }
}

} // namespace

Decision::Decision(Finding f, ann::ReviewEvent event, std::optional<Correction> result)
    : finding_(std::move(f)), event_(std::move(event)), result_(std::move(result)) {
    auto &item = finding_;
    auto &e = event_;
    if (item.snapshot.id != item.sample.key.dataset || item.issue < Issue::missing ||
        item.issue > Issue::spatial || (item.before && item.before->object != item.target) ||
        (item.cell && (item.cell->ignore || item.cell->sample != item.sample.key.id))) {
        throw std::invalid_argument("Unrelated finding evidence");
    }
    if (item.thresholds) {
        validate(*item.thresholds);
    }
    if (item.before) {
        validate(*item.before);
    }
    auto model = item.model ? std::optional<data::Id>{item.model->id} : std::nullopt;
    if (e.role == ann::Role::annotator || e.evidence != item.id || e.model != model ||
        e.anchor != item.anchor || e.verdict < ann::Verdict::confirm ||
        e.verdict > ann::Verdict::defer ||
        (e.verdict == ann::Verdict::correct) != result_.has_value()) {
        throw std::invalid_argument("Invalid human disposition");
    }
    ann::Review(item.target).record(e);
    if (result_) {
        check_result(item, *result_);
    }
}

ann::Review Decision::history(ann::Review prior) const {
    prior.record(event_);
    if (result_ && result_->after && finding_.before) {
        prior.revise(result_->after->object);
    }
    return prior;
}

} // namespace didpix::apps::review
