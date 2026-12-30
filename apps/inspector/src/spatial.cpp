#include <didpix/apps/inspector/spatial.hpp>
#include <didpix/tensor/view.hpp>
#include <unordered_set>
#include <iterator>
#include <algorithm>

namespace didpix::apps::inspector {

namespace {
// Numeric declarations can be partial. Flag only contradictions between
// the supplied envelope and the dimensions supported by the model.
std::optional<model::Issue> conflict(const model::Port &model_port, const model::Port &offered) {
    if (offered.dtype && model_port.dtype && offered.dtype != model_port.dtype) {
        return model::Issue::type;
    }
    if (!offered.shape || !model_port.shape) {
        return {};
    }
    if (offered.shape->size() != model_port.shape->size()) {
        return model::Issue::rank;
    }
    for (size_t i = 0; i < offered.shape->size(); ++i) {
        auto &a = offered.shape->at(i);
        auto &b = model_port.shape->at(i);
        if (std::max(a.min, b.min) > std::min(a.max, b.max)) {
            return model::Issue::dynamic;
        }
    }
    return {};
}
} // namespace

Spatial spatial(const model::Signature &s, std::span<const Requirement> requirements,
                std::span<const model::Port> supplied, std::stop_token stop) {
    tensor::checkpoint(stop);
    Spatial result;
    if (requirements.empty()) {
        return result;
    }
    std::unordered_map<std::string_view, const model::Port *> provided;
    for (auto &input : supplied) {
        tensor::checkpoint(stop);
        if (input.name.empty() || !provided.emplace(input.name, &input).second) {
            throw std::invalid_argument("Ambiguous spatial input");
        }
    }
    // Keep convention findings after structural issues in request order.
    std::vector<model::Finding> gaps;
    std::unordered_set<std::string_view> names;
    for (auto &r : requirements) {
        tensor::checkpoint(stop);
        auto &decl = r.port;
        if (decl.name.empty() || !names.insert(decl.name).second || r.kind < Kind::points ||
            r.kind > Kind::other) {
            throw std::invalid_argument("Invalid spatial input requirement");
        }
        auto issue = [&](model::Issue code) { result.issues.push_back({code, decl.name}); };
        const auto *port = s.find_input(decl.name);
        const auto source = provided.find(decl.name);
        const auto *offered = source == provided.end() ? nullptr : source->second;
        if (r.kind == Kind::calibration && (!port || !offered)) {
            result.missing_calibration.push_back(decl.name);
        }
        if (!port) {
            issue(model::Issue::missing);
            continue;
        }
        auto &p = *port;
        if (auto code = conflict(p, decl)) {
            issue(*code);
        }
        if (offered) {
            if (auto code = conflict(p, *offered)) {
                issue(*code);
            } else if (auto code = conflict(decl, *offered)) {
                issue(*code);
            }
        }
        if ((r.kind == Kind::points || r.kind == Kind::depth) && decl.unit.empty()) {
            issue(model::Issue::unit);
        }
        if ((r.kind == Kind::points || r.kind == Kind::depth) && decl.frame.empty()) {
            issue(model::Issue::frame);
        }
        if (r.kind == Kind::points && decl.fields.empty()) {
            issue(model::Issue::fields);
        }
        if (r.kind == Kind::cameras && decl.sensors.empty()) {
            issue(model::Issue::sensors);
        }
        auto axis = [&](char key) -> const model::Dim * {
            auto i = decl.axes.find(key);
            if (!p.shape || i == std::string::npos || i >= p.shape->size() ||
                decl.axes.rfind(key) != i) {
                return nullptr;
            }
            return &p.shape->at(i);
        };
        bool valid = p.shape && decl.axes.size() == p.shape->size() &&
                     (p.axes.empty() || p.axes == decl.axes);
        if (r.kind == Kind::points) {
            if (auto count = axis('P'); count && valid) {
                result.point_counts.emplace(p.name, *count);
            } else {
                valid = false;
            }
            if (auto f = axis('F')) {
                if (!decl.fields.empty() &&
                    (decl.fields.size() < f->min || decl.fields.size() > f->max)) {
                    issue(model::Issue::fields);
                }
            } else {
                valid = false;
            }
        }
        if (r.kind == Kind::cameras) {
            if (auto v = axis('V')) {
                if (!decl.sensors.empty() &&
                    (decl.sensors.size() < v->min || decl.sensors.size() > v->max)) {
                    issue(model::Issue::sensors);
                }
            } else if (decl.sensors.size() != 1) {
                valid = false;
            }
        }
        if (!valid && (!decl.axes.empty() || r.kind == Kind::points || r.kind == Kind::cameras)) {
            issue(model::Issue::axes);
        }
        if (valid || decl.axes.empty()) {
            model::check_convention(decl, offered, gaps);
        } else {
            // An invalid axis declaration has already produced a finding.
            auto remaining = decl;
            remaining.axes.clear();
            model::check_convention(remaining, offered, gaps);
        }
    }
    result.issues.insert(result.issues.end(), std::make_move_iterator(gaps.begin()),
                         std::make_move_iterator(gaps.end()));
    return result;
}

} // namespace didpix::apps::inspector
