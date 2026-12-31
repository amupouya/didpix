#include <didpix/apps/autolabel/profile.hpp>
#include <set>
#include <stdexcept>

namespace didpix::apps::autolabel {
Profile::Profile(Spec spec, const ann::Schema &schema)
    : spec_(std::move(spec)), classes_(schema, spec_.channels, spec_.activation) {
    const auto &s = spec_;
    const auto &b = s.limits;
    if (s.route > Route::hosted || s.task > Task::track || s.retention > Retention::raw ||
        s.digest.empty() || s.runtime.empty() || s.preprocessing.empty() || s.axes.empty() ||
        (s.route == Route::hosted) != !s.endpoint.empty()) {
        throw std::invalid_argument("Incomplete model interpretation or route");
    }
    if (!b.items || !b.input || !b.workspace || !b.output || !b.candidates ||
        b.fixed_batch > b.items) {
        throw std::invalid_argument("Invalid execution limits");
    }
    const auto &p = s.prompts;
    if ((p.clicks && !p.max_clicks) || (p.text && !p.max_text_bytes) ||
        (s.task == Task::refine && !p.clicks && !p.box && !p.mask && !p.text)) {
        throw std::invalid_argument("Inconsistent prompt capability");
    }
    if (s.route == Route::local &&
        ((s.task != Task::refine && (p.clicks || p.mask || p.box)) ||
         (p.text && s.task != Task::classify) || s.task == Task::track)) {
        throw std::invalid_argument("No matching local execution profile");
    }
    if (!s.vocabulary.empty() || (p.text && s.route == Route::local)) {
        if (!p.text || s.vocabulary.size() != classes_.size()) {
            throw std::invalid_argument("Incomplete vocabulary");
        }
        std::set<std::string_view> names;
        for (size_t i = 0; i < s.vocabulary.size(); ++i) {
            const auto &term = s.vocabulary[i];
            if (!s.channels[i].label || term.empty() || term.size() > p.max_text_bytes ||
                term.find('\0') != std::string::npos || !names.insert(term).second) {
                throw std::invalid_argument("Ambiguous phrase mapping");
            }
        }
    }
}

void Profile::check(std::string_view digest, std::span<const predict::Channel> channels,
                    predict::Activation activation) const {
    if (spec_.digest != digest || spec_.activation != activation ||
        channels.size() != classes_.size()) {
        throw std::invalid_argument("Model or score interpretation changed");
    }
    for (size_t i = 0; i < channels.size(); ++i) {
        if (channels[i].label != spec_.channels[i].label ||
            channels[i].threshold != spec_.channels[i].threshold) {
            throw std::invalid_argument("Class mapping changed");
        }
    }
}
} // namespace didpix::apps::autolabel
