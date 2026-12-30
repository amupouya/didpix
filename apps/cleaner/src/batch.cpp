#include <didpix/apps/cleaner/batch.hpp>
#include <algorithm>
#include <climits>
#include <deque>

namespace didpix::apps::cleaner {

namespace {

unsigned inspect(const Job &job, const Budget &budget, io::Reader source) {
    const auto &limits = budget.media;
    limits.checkpoint();
    validate(job.output);
    limits.check(source.remaining(), 1, limits.encoded);
    auto info = media::inspect_image(source, limits);
    limits.check(info.size(), 1, limits.decoded);
    const auto stored = info;
    auto meta = media::metadata(source, limits);
    auto orientation = job.orientation.value_or(meta.orientation.value_or(1));
    if (orientation < 1 || orientation > 8 || job.sample > img::Sample::lanczos) {
        throw std::invalid_argument("Invalid image correction");
    }
    if (job.size) {
        auto [w, h] = *job.size;
        if (!w || !h || w > INT_MAX || h > INT_MAX) {
            throw std::invalid_argument("Invalid requested size");
        }
        info.width = w;
        info.height = h;
        limits.check(info.size(), 1, limits.decoded);
    }
    auto format = job.output.codec.format;
    if ((format != media::Format::png && info.type != img::DType::u8) ||
        (format == media::Format::jpeg && info.color == img::Format::rgba) ||
        (format == media::Format::webp && info.color == img::Format::gray)) {
        throw media::Unsupported("Incompatible output channels or precision");
    }
    if (job.labels.size() > budget.labels.shapes) {
        throw std::length_error("Label budget exceeded");
    }
    for (auto &label : job.labels) {
        if (label.origin != job.origin || label.shape.space.resource != job.origin.source ||
            label.shape.space.kind != ann::SpaceKind::edges) {
            throw std::invalid_argument("Mismatched annotation origin or space");
        }
        // A clipped polyline has no area-based visibility score. Check its
        // vertices in the stored frame before applying the image transform.
        if (std::holds_alternative<ann::Line>(label.shape.geometry)) {
            const auto box = ann::bounds(label.shape.geometry);
            if (!box || box->x1 < 0 || box->y1 < 0 || box->x2 > stored.width ||
                box->y2 > stored.height) {
                throw std::invalid_argument("Line clipping requires review");
            }
        }
    }
    return orientation;
}

struct Manifest {
    std::vector<unsigned> orientations;
    std::deque<std::pair<size_t, media::Input>> retained;

    media::Image decode(size_t i, const Job &job, const media::Limits &limits) {
        if (retained.empty() || retained.front().first != i) {
            return media::decode_image(job.source, limits);
        }
        auto image = media::decode_image(io::Reader(retained.front().second.bytes()), limits);
        retained.pop_front();
        return image;
    }
};

void check_origins(std::span<const Job> jobs, const media::Limits &limits) {
    auto disorder = std::ranges::adjacent_find(jobs, std::ranges::greater_equal{}, &Job::origin);
    if (disorder == jobs.end()) {
        return;
    }
    if (disorder->origin == (disorder + 1)->origin) {
        throw std::invalid_argument("Duplicate output identity");
    }
    std::vector<pipe::Origin> keys;
    keys.reserve(jobs.size());
    for (const auto &job : jobs) {
        limits.checkpoint();
        keys.push_back(job.origin);
    }
    std::ranges::sort(keys);
    if (std::ranges::adjacent_find(keys) != keys.end()) {
        throw std::invalid_argument("Duplicate output identity");
    }
}

Manifest preflight(std::span<const Job> jobs, const Budget &budget) {
    budget.media.check(jobs.size(), 1, budget.media.records);
    check_origins(jobs, budget.media);
    Manifest manifest;
    manifest.orientations.reserve(jobs.size());
    auto remaining = budget.media.header;
    for (const auto &job : jobs) {
        auto source = job.source;
        if (source.borrowed() || source.remaining() > budget.media.header) {
            manifest.orientations.push_back(inspect(job, budget, source));
            continue;
        }
        // Inspection already needs this complete file. Retain at most one
        // aggregate header budget across jobs, releasing each after decode.
        media::Input input(source, budget.media);
        const auto bytes = input.bytes();
        const auto index = manifest.orientations.size();
        manifest.orientations.push_back(inspect(job, budget, io::Reader(bytes)));
        if (bytes.size() <= remaining) {
            remaining -= bytes.size();
            manifest.retained.emplace_back(index, std::move(input));
        }
    }
    return manifest;
}

} // namespace

Batch run(std::span<const Job> jobs, const Stage &stage, const Reopen &reopen, Budget budget) {
    if (!stage || !reopen || jobs.empty()) {
        throw std::invalid_argument("Expected nonempty work and two callbacks");
    }
    auto manifest = preflight(jobs, budget);
    Batch result{jobs.size()};
    auto &limits = budget.media;
    for (size_t i = 0; i < jobs.size(); ++i) {
        const auto &job = jobs[i];
        limits.checkpoint();
        auto image = manifest.decode(i, job, limits);
        auto corrected =
            correct(job.origin, std::move(image), job.labels,
                    {manifest.orientations[i], job.size, job.sample}, limits, budget.labels);
        // Missing shapes, clipped objects and removed landmarks need a separate
        // approval workflow. Do not silently drop them during a format conversion.
        for (auto &row : corrected.labels) {
            if (!row.geometry || !row.outside.empty() ||
                (row.evidence.visibility && *row.evidence.visibility < 1.0)) {
                throw std::invalid_argument("Label loss requires review");
            }
        }
        auto encoding = limits;
        encoding.encoded =
            std::min<std::uint64_t>(encoding.encoded, budget.total_bytes - result.bytes);
        auto bytes = encode(corrected.image.view(), job.output, encoding);
        limits.checkpoint();
        stage(corrected, bytes);
        ++result.staged;
        result.bytes += bytes.size();
        limits.checkpoint();
        result.check = verify(corrected, job.output, bytes, reopen(job.origin), limits);
        limits.checkpoint();
        if (!result.check.passed()) {
            result.failed = job.origin;
            break;
        }
        ++result.verified;
    }
    return result;
}

} // namespace didpix::apps::cleaner
