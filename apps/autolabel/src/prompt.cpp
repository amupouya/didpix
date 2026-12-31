#include <didpix/apps/autolabel/prompt.hpp>
#include <stdexcept>

namespace didpix::apps::autolabel {
namespace {
void append(predict::Prompt &p, const Action &a) {
    if (auto c = std::get_if<predict::Click>(&a)) {
        p.clicks.push_back(*c);
    } else if (auto b = std::get_if<geo::XYXY>(&a)) {
        p.box = *b;
    } else if (auto mask = std::get_if<std::shared_ptr<const mask::Runs>>(&a)) {
        p.mask = *mask;
    } else {
        p.text = std::get<std::string>(a);
    }
}
} // namespace

Prompts::Prompts(Source t, ProfileRef p, geo::Extent2 size, uint64_t generation, size_t actions,
                 size_t bytes)
    : target_(std::move(t)), profile_(std::move(p)), size_(size), generation_(generation),
      actions_(actions), bytes_(bytes) {
    if (!profile_ || !size.width || !size.height || !actions || !bytes) {
        throw std::invalid_argument("Incomplete prompt scope");
    }
}

void Prompts::check_generation() const {
    if (generation_ == UINT64_MAX) {
        throw std::overflow_error("Prompt generation exhausted");
    }
}

void Prompts::add(Action a) {
    check_generation();
    if (cursor_ == actions_) {
        throw std::length_error("Prompt history limit");
    }
    size_t used = cursor_ ? history_[cursor_ - 1].bytes : 0;
    size_t clicks = cursor_ ? history_[cursor_ - 1].clicks : 0;
    const auto &caps = profile_->spec().prompts;
    if (std::holds_alternative<predict::Click>(a) && ++clicks > caps.max_clicks) {
        throw std::length_error("Click limit");
    }
    data::Limits limits{.bytes = bytes_};
    limits.charge(used, 1, sizeof(Step));
    if (auto text = std::get_if<std::string>(&a)) {
        limits.charge(used, text->size(), 1);
    }
    if (auto mask = std::get_if<std::shared_ptr<const mask::Runs>>(&a); mask && *mask) {
        limits.charge(used, (*mask)->spans().size(), sizeof(mask::Run));
    }
    predict::Prompt single;
    append(single, a);
    (void)predict::guide(single, {{target_.asset.id, target_.asset.revision}, size_, {}}, caps);
    history_.erase(history_.begin() + cursor_, history_.end());
    history_.push_back({std::move(a), used, clicks});
    ++cursor_;
    ++generation_;
}

bool Prompts::undo() {
    if (!cursor_) {
        return false;
    }
    check_generation();
    --cursor_;
    ++generation_;
    return true;
}

bool Prompts::redo() {
    if (cursor_ == history_.size()) {
        return false;
    }
    check_generation();
    ++cursor_;
    ++generation_;
    return true;
}

predict::Prompt Prompts::current() const {
    predict::Prompt result;
    if (cursor_) {
        result.clicks.reserve(history_[cursor_ - 1].clicks);
    }
    for (size_t i = 0; i < cursor_; ++i) {
        append(result, history_[i].value);
    }
    return result;
}

predict::Guidance Prompts::guidance(const pipe::Path &path) const {
    if (path.origin().source != target_.asset.id ||
        path.origin().revision != target_.asset.revision || path.input().width != size_.width ||
        path.input().height != size_.height) {
        throw std::invalid_argument("Changed prompt source");
    }
    return predict::guide(current(), path, profile_->spec().prompts);
}

Features::Features(size_t bytes) : bytes_(bytes) {
    if (!bytes) {
        throw std::invalid_argument("Empty embedding budget");
    }
}

void Features::invalidate() {
    std::lock_guard lock(mutex_);
    key_.reset();
}

std::shared_ptr<const predict::Embedding>
Features::acquire(const FeatureKey &key, const Encode &encode, std::stop_token stop) {
    if (!encode || key.support.empty() || key.encoder.image.source != key.source.asset.id ||
        key.encoder.image.revision != key.source.asset.revision) {
        throw std::invalid_argument("Incomplete feature key");
    }
    std::unique_lock lock(mutex_);
    if (!ready_.wait(lock, stop, [&] { return !running_; }) || stop.stop_requested()) {
        throw std::runtime_error("Feature acquisition cancelled");
    }
    if (owner_ && key_ == key) {
        return owner_;
    }
    if (owner_ && owner_.use_count() > 1) {
        throw std::length_error("Feature slot still leased");
    }
    owner_.reset();
    key_ = key;
    running_ = true;
    lock.unlock();
    try {
        auto slot = std::make_shared<predict::Embedding>(bytes_);
        encode(*slot);
        if (!slot->lookup(key.encoder)) {
            throw std::invalid_argument("Missing encoder output");
        }
        lock.lock();
        if (!key_ || stop.stop_requested()) {
            throw std::runtime_error("Obsolete encoder output");
        }
        owner_ = std::move(slot);
        running_ = false;
        ready_.notify_all();
        return owner_;
    } catch (...) {
        if (!lock.owns_lock()) {
            lock.lock();
        }
        key_.reset();
        running_ = false;
        ready_.notify_all();
        throw;
    }
}
} // namespace didpix::apps::autolabel
