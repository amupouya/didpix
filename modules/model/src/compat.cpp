#include <didpix/model/compat.hpp>
#include <algorithm>
#include <system_error>

namespace didpix::model {

namespace {
void compare_port(const Port &expected, const Port *source, std::vector<Finding> &issues) {
    if (!source) {
        issues.push_back({Issue::missing, expected.name});
        return;
    }
    auto compare = [&](auto member, Issue issue) {
        const auto &wanted = expected.*member;
        if (!wanted.empty() && wanted != source->*member) {
            issues.push_back({issue, expected.name});
        }
    };
    compare(&Port::axes, Issue::axes);
    compare(&Port::unit, Issue::unit);
    compare(&Port::fields, Issue::fields);
    compare(&Port::sensors, Issue::sensors);
    compare(&Port::frame, Issue::frame);
}
} // namespace

void check_convention(const Port &required, const Port *supplied, std::vector<Finding> &issues) {
    if (required.name.empty() || required.name.find('\0') != std::string::npos ||
        (supplied && supplied->name != required.name)) {
        throw std::invalid_argument("Invalid convention name");
    }
    validate_metadata(required);
    compare_port(required, supplied, issues);
}

std::vector<Finding> conventions(const Signature &required, std::span<const Port> supplied) {
    std::unordered_map<std::string_view, const Port *> by_name;
    for (const auto &input : supplied) {
        if (input.name.empty() || !by_name.emplace(input.name, &input).second) {
            throw std::invalid_argument("Ambiguous input convention");
        }
    }
    std::vector<Finding> issues;
    for (const auto &expected : required.inputs()) {
        auto found = by_name.find(expected.name);
        compare_port(expected, found == by_name.end() ? nullptr : found->second, issues);
    }
    return issues;
}

std::vector<Finding> compatibility(const Graph &graph, const Profile &profile,
                                   const Properties &roles, const Files &files,
                                   std::stop_token stop) {
    auto poll = [&] {
        if (stop.stop_requested()) {
            throw std::system_error(std::make_error_code(std::errc::operation_canceled));
        }
    };
    poll();
    if (profile.engine.empty() || profile.version.empty() || profile.device.empty() ||
        profile.max_ir <= 0) {
        throw std::invalid_argument("Incomplete runtime profile");
    }
    const auto &info = graph.info();
    std::vector<Finding> issues;
    for (const auto &gap : info.limitations) {
        issues.push_back({Issue::structure, gap});
    }
    if (info.meta.ir > profile.max_ir) {
        issues.push_back({Issue::version, std::to_string(info.meta.ir)});
    }
    for (const auto &[domain, revision] : info.meta.opsets) {
        const auto limit = profile.opsets.find(domain);
        if (limit == profile.opsets.end() || revision > limit->second) {
            issues.push_back({Issue::domain, domain + "@" + std::to_string(revision)});
        }
    }
    if (!profile.operators.empty()) {
        for (const auto &node : info.nodes) {
            poll();
            if (!profile.operators.contains({node.domain, node.op})) {
                issues.push_back({Issue::operation, node.op});
            }
        }
    }
    for (const auto ports : {info.signature.inputs(), info.signature.outputs()}) {
        for (const auto &p : ports) {
            poll();
            if (!p.dtype || !profile.types.contains(*p.dtype)) {
                issues.push_back({Issue::type, p.name});
            }
            if (!p.shape) {
                issues.push_back({Issue::rank, p.name});
            } else if (!profile.dynamic && std::ranges::any_of(*p.shape, [](const auto &d) {
                           return d.min != d.max;
                       })) {
                issues.push_back({Issue::dynamic, p.name});
            }
        }
    }
    for (const auto &p : info.signature.outputs()) {
        auto it = roles.find(p.name);
        if (it == roles.end() || it->second.find_first_not_of(" \t\r\n") == std::string::npos) {
            issues.push_back({Issue::meaning, p.name});
        }
    }
    for (const auto &[name, role] : roles) {
        try {
            (void)info.signature.output(name);
        } catch (const std::out_of_range &) {
            issues.push_back({Issue::meaning, name});
        }
    }
    if (!info.manifest.empty() && !profile.external) {
        issues.push_back({Issue::external, "External data unsupported"});
    }
    try {
        verify(info.manifest, files, stop);
    } catch (const std::invalid_argument &e) {
        issues.push_back({Issue::external, e.what()});
    }
    return issues;
}
} // namespace didpix::model
