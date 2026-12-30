#include <didpix/apps/playground/recipe.hpp>

#include <algorithm>

namespace didpix::apps::playground {

Recipe::Recipe(data::Version version, std::vector<Step> steps, size_t limit)
    : version_(version), limit_(limit) {
    if (steps.size() > limit) {
        throw std::length_error("Recipe stage limit");
    }
    std::vector<data::Id> ids;
    ids.reserve(steps.size());
    for (auto &step : steps) {
        ids.push_back(step.id);
    }
    std::ranges::sort(ids);
    if (std::ranges::adjacent_find(ids) != ids.end()) {
        throw std::invalid_argument("Repeated recipe stage");
    }
    steps_ = std::make_shared<const std::vector<Step>>(std::move(steps));
}

size_t Recipe::index(data::Id id) const {
    auto it = std::ranges::find(*steps_, id, &Step::id);
    if (it == steps_->end()) {
        throw std::out_of_range("Unknown recipe stage");
    }
    return it - steps_->begin();
}

Recipe Recipe::next(std::vector<Step> steps) const {
    if (version_.revision == UINT64_MAX) {
        throw std::overflow_error("Recipe revision exhausted");
    }
    return Recipe({version_.id, version_.revision + 1}, std::move(steps), limit_);
}

Recipe Recipe::insert(size_t position, Step step) const {
    if (position > steps_->size()) {
        throw std::out_of_range("Insertion past recipe");
    }
    if (steps_->size() == limit_) {
        throw std::length_error("Recipe stage limit");
    }
    auto rows = *steps_;
    rows.insert(rows.begin() + position, std::move(step));
    return next(std::move(rows));
}

Recipe Recipe::erase(data::Id id) const {
    auto i = index(id);
    auto rows = *steps_;
    rows.erase(rows.begin() + i);
    return next(std::move(rows));
}

Recipe Recipe::move(data::Id id, size_t position) const {
    auto i = index(id);
    if (position >= steps_->size()) {
        throw std::out_of_range("Move past recipe");
    }
    if (i == position) {
        return *this;
    }
    auto rows = *steps_;
    auto step = std::move(rows[i]);
    rows.erase(rows.begin() + i);
    rows.insert(rows.begin() + position, std::move(step));
    return next(std::move(rows));
}

Recipe Recipe::enable(data::Id id, bool enabled) const {
    auto i = index(id);
    if ((*steps_)[i].enabled == enabled) {
        return *this;
    }
    auto rows = *steps_;
    rows[i].enabled = enabled;
    return next(std::move(rows));
}

Recipe Recipe::adjust(data::Id id, Operation operation) const {
    auto i = index(id);
    auto rows = *steps_;
    rows[i].operation = std::move(operation);
    return next(std::move(rows));
}

} // namespace didpix::apps::playground
