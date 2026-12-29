#include <didpix/apps/cleaner/quality.hpp>
#include <cmath>

namespace didpix::apps::cleaner {

Quality quality(img::View gray, Thresholds t, std::stop_token stop) {
    auto fraction = [](double x) { return x >= 0 && x <= 1; };
    if (!fraction(t.max_dark) || !fraction(t.max_bright) || !std::isfinite(t.min_sharpness) ||
        t.min_sharpness < 0) {
        throw std::invalid_argument("Invalid quality thresholds");
    }
    const double score = img::sharpness(gray, stop);
    const auto e = img::exposure(gray, t.dark, t.bright);
    return {e, score, e.dark > t.max_dark, e.bright > t.max_bright, score < t.min_sharpness};
}

} // namespace didpix::apps::cleaner
