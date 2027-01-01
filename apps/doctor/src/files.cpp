#include <didpix/apps/doctor/files.hpp>
#include "inspection.hpp"
#include <didpix/media/image.hpp>
#include <didpix/media/tiff.hpp>
#include <system_error>
#include <limits>
#include <algorithm>

namespace didpix::apps::doctor {
namespace {

// Verify every encoded block without allocating a second raster for discarded pixels.
void scan_page(media::Tiff &file, std::size_t index, const media::Page &page,
               const media::Limits &limits) {
    (void)file.visit(index, {0, 0, page.width, page.height},
                     std::numeric_limits<std::size_t>::max(), limits.decoded,
                     [](media::Rect, img::View) {});
}

void dimensions(Report &report, const Asset &asset, data::Extent actual) {
    if (asset.extent && *asset.extent != actual) {
        report.add(Rule::dimensions, {asset.sample, asset.role});
    }
}

Rule problem(fmt::State state) {
    switch (state) {
    case fmt::State::malformed:
        return Rule::invalid_label;
    case fmt::State::unsupported:
        return Rule::unsupported;
    case fmt::State::unreadable:
        return Rule::unreadable;
    case fmt::State::missing:
        return Rule::missing_label;
    default:
        return Rule::unverified;
    }
}

} // namespace

void files(Report &report, std::span<const Asset> assets, const media::OpenFrame &open,
           media::Limits limits) {
    Inspection check_run(report, Check::files, assets.size());
    limits.stop = report.limits().stop;
    for (std::size_t i = 0; i < assets.size(); ++i) {
        const auto &asset = assets[i];
        report.require(asset.sample);
        Location where{asset.sample, asset.role};
        try {
            auto reader = open(i);
            if (!reader) {
                report.add(Rule::missing_media, where);
                continue;
            }
            const media::EncodedImage encoded(*reader, limits);
            const auto type = encoded.format();
            if (asset.expected != media::Format::unknown && asset.expected != type) {
                report.add(Rule::wrong_format, where);
            }
            if (type == media::Format::tiff) {
                media::Tiff stack(*reader, limits);
                limits.check(stack.pages(), 1, limits.records);
                for (std::size_t j = 0; j < stack.pages(); ++j) {
                    where.detail = j;
                    auto p = stack.page(j);
                    if (asset.extent &&
                        (asset.extent->width != p.width || asset.extent->height != p.height ||
                         asset.extent->depth != stack.pages())) {
                        report.add(Rule::dimensions, where);
                    }
                    scan_page(stack, j, p, limits);
                }
            } else if (type == media::Format::png || type == media::Format::jpeg ||
                       type == media::Format::webp) {
                auto image = media::decode_image(encoded);
                dimensions(report, asset, {image.info.width, image.info.height});
            } else {
                report.add(type == media::Format::unknown ? Rule::unverified : Rule::unsupported,
                           where);
                report.incomplete();
            }
        } catch (const media::Corrupt &) {
            report.add(Rule::corrupt, where);
        } catch (const media::Unsupported &) {
            report.add(Rule::unsupported, where);
            report.incomplete();
        } catch (const std::system_error &e) {
            if (e.code() == std::errc::operation_canceled) {
                throw;
            }
            report.add(Rule::unreadable, where);
        }
    }
}

void sidecars(Report &report, const fmt::Layout &layout, const fmt::PairRule &rule,
              std::span<const std::optional<data::Ref>> samples) {
    auto entries = layout.entries();
    Inspection check_run(report, Check::sidecars, entries.size());
    if (entries.size() != samples.size()) {
        throw std::invalid_argument("Inventory binding count");
    }
    for (auto ref : samples) {
        if (ref) {
            report.require(*ref);
        }
    }
    auto l = report.limits();
    fmt::LayoutLimits limits{l.rows, l.bytes, l.rows, l.stop};
    for (auto conflict : layout.conflicts(limits)) {
        report.add(Rule::ambiguous, {samples[conflict.second], entries[conflict.second].key.id,
                                     entries[conflict.first].key.id});
    }
    for (const auto &pair : layout.pair(rule, limits)) {
        using enum fmt::Association::Kind;
        const auto i = pair.media ? *pair.media : *pair.label;
        Location where{samples[i], entries[i].key.id};
        switch (pair.kind) {
        case missing:
            report.add(Rule::missing_label, where);
            break;
        case orphan:
            report.add(Rule::orphan, where);
            break;
        case ambiguous:
            report.add(Rule::ambiguous, where);
            break;
        case paired: {
            const auto &label = entries[*pair.label];
            if (label.state != fmt::State::present && label.state != fmt::State::empty) {
                where.detail = label.key.id;
                report.add(problem(label.state), where);
            }
            break;
        }
        }
    }
}

void format(Report &report, Location where, const fmt::ProfileKey &expected,
            const fmt::Match &match) {
    Inspection check_run(report, Check::format, match.candidates.size());
    if (where.sample) {
        report.require(*where.sample);
    }
    if (match.state == fmt::Resolution::ambiguous) {
        report.add(Rule::ambiguous, where);
    } else if (match.state == fmt::Resolution::conflicting) {
        report.add(Rule::wrong_format, where);
    } else if (match.state != fmt::Resolution::unique || match.candidates.size() != 1 ||
               !match.candidates.front().confirmed) {
        report.add(Rule::unverified, where);
        report.incomplete();
    } else if (match.candidates.front().key != expected) {
        report.add(Rule::wrong_format, where);
    } else if (!match.candidates.front().available) {
        report.add(Rule::unsupported, where);
        report.incomplete();
    }
}

} // namespace didpix::apps::doctor
