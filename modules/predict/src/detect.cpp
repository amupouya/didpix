#include <didpix/predict/detect.hpp>

#include <cmath>
#include <stdexcept>

namespace didpix::predict {
namespace {
Box geometry(Matrix m, size_t row, const Head &head) {
    double a = m.at(row, 0), b = m.at(row, 1), c = m.at(row, 2), d = m.at(row, 3);
    if (head.normalized_to) {
        auto s = *head.normalized_to;
        a *= s.width;
        b *= s.height;
        c *= s.width;
        d *= s.height;
    }
    switch (head.format) {
    case Format::xyxy: {
        geo::XYXY box{a, b, c, d};
        (void)geo::measure(box);
        return box;
    }
    case Format::xywh:
        return geo::convert<geo::XYXY>(geo::XYWH{a, b, c, d});
    case Format::cxcywh:
        return geo::convert<geo::XYXY>(geo::CXCYWH{a, b, c, d});
    case Format::rotated:
        return geo::canonical({a, b, c, d, m.at(row, 4)});
    }
    throw std::invalid_argument("Unknown box convention");
}
} // namespace

std::vector<Detection> detect(Matrix rows, const Head &head, const Classes &classes, size_t limit,
                              std::stop_token stop) {
    auto field = head.format == Format::rotated ? 5u : 4u;
    if (!head.top || head.format < Format::xyxy || head.format > Format::rotated ||
        (head.final && (head.objectness || head.top != 1)) ||
        (head.objectness && *head.objectness != Activation::probability &&
         *head.objectness != Activation::sigmoid) ||
        rows.fields() != field + (head.final ? 2 : classes.size() + head.objectness.has_value())) {
        throw std::invalid_argument("Incompatible detection head");
    }
    if (auto s = head.normalized_to; s && (!(s->width > 0 && s->height > 0) ||
                                           !std::isfinite(s->width) || !std::isfinite(s->height))) {
        throw std::invalid_argument("Invalid coordinate scale");
    }
    std::vector<Detection> out;
    std::vector<Score> scores;
    for (size_t i = 0; i < rows.rows(); ++i) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Detection cancelled");
        }
        if (head.final) {
            double index = rows.at(i, field + 1);
            if (!(index >= 0 && index < classes.size()) || index != std::floor(index)) {
                throw std::invalid_argument("Invalid detection channel");
            }
            // A final row has at most one mapped class. Emit directly
            // without materializing a ranked vector for every image.
            if (auto score = classes.resolve(static_cast<size_t>(index), rows.at(i, field))) {
                if (out.size() == limit) {
                    throw std::length_error("Detection limit");
                }
                out.push_back({i, geometry(rows, i, head), *score});
            }
            continue;
        }
        const double weight =
            head.objectness ? probability(rows.at(i, field), *head.objectness) : 1;
        classes.rank_bytes(rows.from(i, field + head.objectness.has_value()), scores, head.top,
                           weight, rows.stride());
        // Padded rows below the threshold need not contain valid boxes.
        if (scores.empty()) {
            continue;
        }
        if (scores.size() > limit - out.size()) {
            throw std::length_error("Detection limit");
        }
        auto box = geometry(rows, i, head);
        for (auto score : scores) {
            out.push_back({i, box, score});
        }
    }
    return out;
}
} // namespace didpix::predict
