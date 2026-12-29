#include <didpix/eval/overlap.hpp>

#include <stdexcept>

namespace didpix::eval {
namespace {
double score(double iou, double common, double predicted, Use use) {
    if (use < Use::regular || use > Use::crowd) {
        throw std::invalid_argument("Invalid overlap policy");
    }
    auto result = use == Use::crowd ? common / predicted : iou;
    check_unit(result);
    return result;
}
} // namespace

double similarity(geo::XYXY a, geo::XYXY b, Use use) {
    auto o = geo::overlap(a, b);
    return score(o.iou, o.intersection_area, use == Use::crowd ? geo::measure(a).area : 1, use);
}

double similarity(geo::OBB a, geo::OBB b, Use use) {
    auto o = geo::overlap(a, b);
    return score(o.iou, o.intersection_area, use == Use::crowd ? geo::area(a) : 1, use);
}

double similarity(geo::PolyView a, geo::PolyView b, Use use) {
    if (a.empty() || b.empty()) {
        throw std::invalid_argument("Empty detection polygon");
    }
    auto o = geo::overlap(a, b);
    return score(o.iou.value(), o.intersection_area, use == Use::crowd ? geo::area(a) : 1, use);
}

double similarity(const Solid &a, const Solid &b, Projection projection, Use use) {
    if (a.frame != b.frame) {
        throw std::invalid_argument("Incompatible spatial frames");
    }
    (void)geo::Pose(a.frame, b.frame);
    if (projection == Projection::bird_eye) {
        auto left = geo::footprint(a.box), right = geo::footprint(b.box);
        return similarity({&left, 1}, {&right, 1}, use);
    }
    if (projection != Projection::volume) {
        throw std::invalid_argument("Invalid spatial protocol");
    }
    auto o = geo::overlap(a.box, b.box);
    return score(o.iou, o.intersection_volume, use == Use::crowd ? geo::volume(a.box) : 1, use);
}
} // namespace didpix::eval
