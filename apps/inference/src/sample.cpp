#include <didpix/apps/inference/sample.hpp>

namespace didpix::apps::inference {

Sampled sample(const media::Timeline &t, Sampling p, size_t limit, std::stop_token stop) {
    if (!p.stride || (p.window && p.window->first > p.window->second)) {
        throw std::invalid_argument("Invalid sampling interval");
    }
    Sampled result;
    std::optional<scene::Time> last;
    auto frames = t.frames();
    for (size_t i = p.first; i < frames.size();) {
        if (stop.stop_requested()) {
            throw std::runtime_error("Sampling cancelled");
        }
        bool keep = true;
        if (p.window || p.spacing_ns) {
            if (auto pts = frames[i].pts) {
                auto time = t.clock().stamp(*pts);
                keep = (!p.window || (time >= p.window->first && time < p.window->second)) &&
                       (!last || scene::gap(*last, time) >= p.spacing_ns);
                if (keep) {
                    last = time;
                }
            } else {
                keep = false;
                if (result.untimed.size() == limit) {
                    throw std::length_error("Sampling limit");
                }
                result.untimed.push_back(i);
            }
        }
        if (keep) {
            if (result.order.size() == limit) {
                throw std::length_error("Sampling limit");
            }
            result.order.push_back(i);
        }
        if (p.stride >= frames.size() - i) {
            break;
        }
        i += p.stride;
    }
    result.excluded = frames.size() - result.order.size() - result.untimed.size();
    return result;
}

} // namespace didpix::apps::inference
