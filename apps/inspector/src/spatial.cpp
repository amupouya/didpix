#include <didpix/apps/inspector/spatial.hpp>
#include <didpix/tensor/view.hpp>
#include <unordered_set>
#include <iterator>
#include <array>

namespace didpix::apps::inspector {

Spatial spatial(const model::Signature &s, std::span<const Requirement> requirements,
                std::span<const model::Port> supplied, std::stop_token stop) {
    tensor::checkpoint(stop);
    Spatial result;
    std::unordered_set<std::string_view> provided;
    for (auto &input : supplied) {
        provided.insert(input.name);
    }
    std::unordered_map<std::string_view, const model::Port *> ports;
    for (auto &p : s.inputs()) {
        ports.emplace(p.name, &p);
    }
    std::vector<model::Port> expected;
    std::unordered_set<std::string_view> names;
    for (auto &r : requirements) {
        tensor::checkpoint(stop);
        auto &decl = r.port;
        if (decl.name.empty() || !names.insert(decl.name).second || r.kind < Kind::points ||
            r.kind > Kind::other) {
            throw std::invalid_argument("Invalid spatial input requirement");
        }
        auto issue = [&](model::Issue code) { result.issues.push_back({code, decl.name}); };
        auto it = ports.find(decl.name);
        if (r.kind == Kind::calibration && (it == ports.end() || !provided.contains(decl.name))) {
            result.missing_calibration.push_back(decl.name);
        }
        if (it == ports.end()) {
            issue(model::Issue::missing);
            continue;
        }
        auto &p = *it->second;
        if (decl.dtype && decl.dtype != p.dtype) {
            issue(model::Issue::type);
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
                if (decl.fields.size() < f->min || decl.fields.size() > f->max) {
                    issue(model::Issue::fields);
                }
            } else {
                valid = false;
            }
        }
        if (r.kind == Kind::cameras) {
            if (auto v = axis('V')) {
                if (decl.sensors.size() < v->min || decl.sensors.size() > v->max) {
                    issue(model::Issue::sensors);
                }
            } else if (decl.sensors.size() != 1) {
                valid = false;
            }
        }
        if (!valid && (!decl.axes.empty() || r.kind == Kind::points || r.kind == Kind::cameras)) {
            issue(model::Issue::axes);
        }
        auto &entry = expected.emplace_back(decl);
        entry.shape = p.shape;
        if (!valid) {
            entry.axes.clear();
        }
    }
    if (!expected.empty()) {
        model::Signature contract(std::move(expected), {s.outputs().begin(), s.outputs().end()});
        auto gaps = model::conventions(contract, supplied);
        result.issues.insert(result.issues.end(), std::make_move_iterator(gaps.begin()),
                             std::make_move_iterator(gaps.end()));
    }
    return result;
}

} // namespace didpix::apps::inspector
