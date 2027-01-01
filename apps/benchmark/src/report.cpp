#include <didpix/apps/benchmark/report.hpp>
#include <nlohmann/json.hpp>
#include <array>
#include <cmath>
#include <set>
#include <sstream>
#include <stdexcept>

// The macro readers use get_to, which also needs an in-place optional conversion.
namespace nlohmann {
template <class T>
struct adl_serializer<std::optional<T>> {
    static void from_json(const json &j, std::optional<T> &v) {
        if (j.is_null()) {
            v.reset();
        } else {
            v = j.get<T>();
        }
    }

    static void to_json(json &j, const std::optional<T> &v) {
        if (v) {
            j = *v;
        } else {
            j = nullptr;
        }
    }
};
} // namespace nlohmann

namespace didpix::apps::benchmark {
using Json = nlohmann::json;
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Spec, model, build, hardware, runtime, device, precision,
                                   sidecars, preprocessing, postprocessing, placement_evidence,
                                   scope, placement, cache, threads, workers, batch, profiling)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Units, items, frames, points, voxels, occupied, bytes)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Sample, id, revision, shape, units, region)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Workload, source, synthetic, seed, samples)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Protocol, warmups, blocks, max_samples, max_workers, seed)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Interval, stage, begin, end, clock, completion, bytes)

void to_json(Json &j, const Trace &t) {
    j = t.events();
}

void from_json(const Json &j, Trace &t) {
    for (auto &item : j) {
        t.record(item.get<Interval>());
    }
}
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Receipt, status, latency, late)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Observation, first, count, worker, start, elapsed, trace,
                                   receipts)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Memory, kind, source, period, baseline, peak, first, last,
                                   readings)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Block, index, wall, samples, memory, issue)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Check, proof, reference, metric, samples, elements, mismatches,
                                   absolute, relative, equal_nan, score)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Startup, setup, fresh, read, construct, first, warmups)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Run, spec, excluded, issue, startup, blocks, evidence, teardown)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Experiment, workload, protocol, runs)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Requirements, allowed, control, min_items_per_second,
                                   min_quality, max_request_p95, counter, max_peak)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Pairing, baseline, candidate, rules)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Report, experiment, pairs, references)

namespace {
void alias(std::string_view id) {
    if (id.size() > 512 || id.starts_with('/') || id.starts_with('~') || id.find("..") != id.npos ||
        id.find('\\') != id.npos || id.find(":/") != id.npos || id.find(" /") != id.npos) {
        throw std::invalid_argument("Use opaque aliases instead of paths");
    }
}

void strings(const Json &j) {
    if (j.is_number_float() && !std::isfinite(j.get<double>())) {
        throw std::invalid_argument("Non-finite report value");
    }
    if (j.is_string()) {
        alias(j.get_ref<const std::string &>());
    }
    if (j.is_structured()) {
        for (auto &[key, v] : j.items()) {
            alias(key);
            strings(v);
        }
    }
}

void audit(const Report &r) {
    const auto &x = r.experiment;
    const auto &p = x.protocol;
    if (!p.blocks || !p.max_workers || !p.max_samples || p.warmups > p.max_samples ||
        x.runs.empty() || x.runs.size() > p.max_samples / p.blocks || r.references.size() > 256 ||
        r.pairs.size() > 256) {
        throw std::invalid_argument("Invalid experiment limits");
    }
    for (auto &id : r.references) {
        if (id.empty()) {
            throw std::invalid_argument("Missing evidence ID");
        }
    }
    size_t seen = 0;
    for (auto &run : x.runs) {
        validate(run.spec);
        validate(run.evidence);
        auto layout = partition(x.workload, run.spec.batch);
        if (run.startup.size() > run.spec.workers || run.blocks.size() > p.blocks ||
            (!run.excluded.empty() && (!run.blocks.empty() || !run.startup.empty())) ||
            (run.excluded.empty() && run.spec.workers > p.max_workers)) {
            throw std::invalid_argument("Invalid run");
        }
        for (auto &s : run.startup) {
            if (s.warmups.size() > p.warmups) {
                throw std::invalid_argument("Extra warmup");
            }
        }

        std::optional<uint32_t> previous;
        for (auto &b : run.blocks) {
            if (b.index >= p.blocks || (previous && b.index <= *previous) ||
                b.samples.size() > p.max_samples - seen) {
                throw std::invalid_argument("Invalid round");
            }
            previous = b.index;
            seen += b.samples.size();
            (void)complete(b, layout, run.spec.workers);
        }
    }
    for (auto &q : r.pairs) {
        for (auto axis : q.rules.allowed) {
            (void)name(axis);
        }
        if (q.rules.counter) {
            validate(*q.rules.counter);
        }
        (void)x.runs.at(q.baseline);
        (void)x.runs.at(q.candidate);
        if (q.rules.control) {
            (void)x.runs.at(*q.rules.control);
        }
    }
}

// HTML does not serialize numeric samples, trace events or receipts. Check
// every free-text field and floating-point setting without cloning those arrays.
void check_metadata(const Report &r) {
    alias(r.experiment.workload.source);
    for (const auto &id : r.references) {
        alias(id);
    }
    for (const auto &pair : r.pairs) {
        strings(Json(pair.rules));
    }
    for (const auto &run : r.experiment.runs) {
        strings(Json(run.spec));
        strings(Json(run.evidence));
        alias(run.excluded);
        alias(run.issue);
        for (const auto &block : run.blocks) {
            alias(block.issue);
            for (const auto &memory : block.memory) {
                alias(memory.source);
            }
        }
    }
}

Json document(const Report &r) {
    return Json{{"schema", "didpix.benchmark/1"}, {"unit", "ns"}, {"data", r}};
}

std::string escape(std::string_view s) {
    std::string out;
    for (char c : s) {
        switch (c) {
        case '<':
            out += "&lt;";
            break;
        case '>':
            out += "&gt;";
            break;
        case '&':
            out += "&amp;";
            break;
        case '"':
            out += "&quot;";
            break;
        case 39:
            out += "&#39;";
            break;
        default:
            out += c;
        }
    }
    return out;
}

std::string number(auto value) {
    return value ? std::to_string(*value) : "—";
}

void latency(std::ostream &o, std::string label, const Distribution &d) {
    o << "<tr><td>" << label << "</td><td>" << d.count << "</td><td>" << number(d.median)
      << "</td><td>" << number(d.mad) << "</td><td>" << number(d.p95) << "</td><td>"
      << number(d.p99) << "</td></tr>";
}

void details(std::ostream &o, const Run &r, const Summary &s) {
    auto &v = r.spec;
    constexpr std::array scopes{"Model execution", "Pipeline", "End to end"};
    constexpr std::array cache{"unknown", "cold", "reused"};
    o << "<p>" << scopes.at(static_cast<size_t>(v.scope))
      << (v.placement == Placement::resident ? " · resident buffers" : " · host buffers")
      << " · cache " << cache.at(static_cast<size_t>(v.cache))
      << (v.profiling ? " · profiling" : "") << "</p>";
    o << "<p>Placement evidence — "
      << (v.placement_evidence.empty() ? "unknown" : escape(v.placement_evidence)) << "</p>";
    if (!v.preprocessing.empty() || !v.postprocessing.empty()) {
        o << "<p>Input " << escape(v.preprocessing) << " · output " << escape(v.postprocessing)
          << "</p>";
    }
    o << "<p>" << escape(v.model) << " · " << escape(v.build) << " · " << escape(v.hardware)
      << " · " << escape(v.runtime) << " · " << escape(v.precision) << " · " << v.threads
      << " threads · " << v.workers << " workers · batch " << v.batch << "</p><p>"
      << escape(r.excluded) << " " << escape(r.issue) << "</p>";
    o << "<p>" << s.completed.items << " of " << s.offered.items << " delivered · " << s.accepted
      << " accepted · " << s.rejected << " rejected · " << s.dropped << " dropped · " << s.failed
      << " failed · " << s.cancelled << " cancelled · " << s.late << " late · " << s.incomplete
      << " incomplete rounds</p>";
    o << "<p>Wall " << s.wall << " ns · " << number(per_second(s.completed.items, s.wall))
      << " items/s · " << number(per_second(s.completed.frames, s.wall)) << " frames/s · "
      << number(per_second(s.completed.points, s.wall)) << " points/s · "
      << number(per_second(s.completed.voxels, s.wall)) << " voxels/s · " << s.completed.occupied
      << " occupied · " << s.completed.bytes << " bytes</p>";
    if (s.completed.voxels) {
        o << "<p>Voxel occupancy " << (100.0 * s.completed.occupied / s.completed.voxels)
          << "%</p>";
    }
    if (s.completed.items) {
        o << "<p>Wall time per item " << (double(s.wall) / s.completed.items) << " ns</p>";
    }
    for (auto &[size, count] : s.batches) {
        o << "<span>" << count << " × batch " << size << "</span> ";
    }
    for (auto &a : r.startup) {
        o << "<p>Setup " << a.setup << " · read " << number(a.read) << " · construct "
          << number(a.construct) << " · first observed " << number(a.first)
          << (a.fresh ? " (fresh)" : " (prior use unknown)") << " · warmups " << a.warmups.size()
          << "</p>";
    }
    o << "<p>Worker release " << number(r.teardown) << " ns</p>";
    o << "<table><tr><th>Boundary "
         "(ns)</th><th>N</th><th>Median</th><th>MAD</th><th>P95</th><th>P99</th></tr>";
    latency(o, "Request", s.request);
    latency(o, "Batch", s.batch);
    for (auto &[key, d] : s.stages) {
        auto [stage, clock, end] = key;
        latency(o,
                name(stage) + (clock == Clock::device ? " · device" : " · wall") +
                    (end == Completion::submitted  ? " · submitted"
                     : end == Completion::combined ? " · combined"
                                                   : " · ready"),
                d);
    }
    o << "</table><p>Output evidence — " << escape(r.evidence.reference) << " "
      << escape(r.evidence.metric) << " " << number(r.evidence.score) << " · " << r.evidence.samples
      << " samples · " << r.evidence.mismatches << " mismatches</p>";
    Tick maximum = 0;
    for (auto &b : r.blocks) {
        maximum = std::max(maximum, b.wall);
    }
    o << "<details><summary>Round durations and memory</summary>";
    constexpr std::array counters{"Process RSS", "Allocator live", "Reserved", "Whole device"};
    for (auto &b : r.blocks) {
        o << "<div>Round " << b.index << " <meter max='" << std::max<Tick>(1, maximum)
          << "' value='" << b.wall << "'></meter> " << b.wall << " ns</div>";
        if (!b.issue.empty()) {
            o << "<p>Round " << b.index << " " << escape(b.issue) << "</p>";
        }
        for (auto &m : b.memory) {
            o << "<p>" << counters.at(static_cast<size_t>(m.kind)) << " · " << escape(m.source)
              << " baseline " << m.baseline << " peak " << m.peak << " growth " << m.growth()
              << " bytes · period " << m.period << " ns</p>";
        }
    }
    o << "</details>";
}
} // namespace

std::string json(const Report &r, size_t limit) {
    audit(r);
    auto doc = document(r);
    strings(doc);
    auto text = doc.dump();
    if (text.size() > limit) {
        throw std::length_error("Report capacity");
    }
    return text;
}

Report read(std::string_view input, size_t limit) {
    if (input.size() > limit) {
        throw std::length_error("Report capacity");
    }
    try {
        std::vector<std::set<std::string>> keys;
        auto j = Json::parse(input, [&](int depth, Json::parse_event_t event, Json &value) {
            if (depth > 32) {
                throw std::invalid_argument("Report nesting limit");
            }
            using Event = Json::parse_event_t;
            if (event == Event::object_start) {
                keys.emplace_back();
            }
            if (event == Event::object_end) {
                keys.pop_back();
            }
            if (event == Event::key && !keys.back().insert(value.get<std::string>()).second) {
                throw std::invalid_argument("Duplicate report key");
            }
            if (event == Event::value && value.type() == Json::value_t::number_integer &&
                value.get<int64_t>() < 0) {
                throw std::invalid_argument("Negative integer in an unsigned field");
            }
            return true;
        });
        if (j.at("schema") != "didpix.benchmark/1" || j.at("unit") != "ns") {
            throw std::invalid_argument("Unsupported report");
        }
        strings(j);
        auto r = j.at("data").get<Report>();
        // Reject narrowing conversions and unrecognized fields, including accidental payloads.
        if (j != document(r)) {
            throw std::invalid_argument("Noncanonical report fields");
        }
        audit(r);
        return r;
    } catch (const Json::exception &) {
        throw std::invalid_argument("Malformed benchmark report");
    }
}

std::string html(const Report &r) {
    audit(r);
    check_metadata(r);
    const auto &x = r.experiment;
    std::ostringstream o;
    o << R"(<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width">
<title>DidPix Benchmark</title><style>body{margin:4% auto;padding:0 3%;max-width:980px;background:#f5f7fa;color:#192a43;font:16px/1.6 system-ui}article{padding:1.5em;margin:1.5em 0;background:white;overflow:auto;border-radius:12px}table{width:100%;text-align:right;font-variant-numeric:tabular-nums}td,th{padding:.35em;border-bottom:1px solid #ddd}td:first-child,th:first-child{text-align:left}h2,span{color:#006457}meter{width:65%}</style><body><h1>DidPix Benchmark</h1>)";
    o << escape(x.workload.source) << (x.workload.synthetic ? " · synthetic" : " · recorded")
      << " · " << x.workload.samples.size() << " inputs · seed " << x.workload.seed << " · "
      << x.protocol.blocks << " planned rounds"
      << "<p>Missing values are shown as —. P95 needs 200 samples and P99 needs 1,000. Stages may "
         "overlap.</p>";
    std::map<Shape, size_t> shapes, regions;
    for (auto &row : x.workload.samples) {
        ++shapes[row.shape];
        if (!row.region.empty()) {
            ++regions[row.region];
        }
    }
    auto histogram = [&](const auto &bins, const char *label) {
        if (bins.empty()) {
            return;
        }
        o << "<details><summary>" << label << "</summary>";
        for (auto &[shape, count] : bins) {
            o << "<div>" << count << " inputs · [";
            for (size_t i = 0; i < shape.size(); ++i) {
                o << (i ? " × " : "") << shape[i];
            }
            o << "]</div>";
        }
        o << "</details>";
    };
    histogram(shapes, "Input shapes");
    histogram(regions, "Regions");
    for (size_t i = 0; i < x.runs.size(); ++i) {
        auto &v = x.runs[i];
        auto s = summarize(x.workload, v.blocks);
        o << "<article><h2>" << i << " · " << escape(v.spec.device) << "</h2>Delivery <meter max=\""
          << std::max<uint64_t>(1, s.offered.items) << "\" value=\"" << s.completed.items
          << "\"></meter>";
        details(o, v, s);
        o << "</article>";
    }
    constexpr std::array verdicts{"Descriptive only", "Inconclusive", "Improved", "Regressed",
                                  "Invalid"};
    for (auto &p : r.pairs) {
        auto c = compare(x, p.baseline, x, p.candidate, p.rules);
        o << "<article><h2>Case " << p.candidate << " / " << p.baseline << " · "
          << verdicts.at(static_cast<size_t>(c.verdict)) << "</h2>Time ratio " << number(c.time)
          << " · throughput ratio " << number(c.throughput) << " · MAD " << number(c.mad)
          << " · 95% interval [" << number(c.lower) << ", " << number(c.upper) << "] · A/A noise "
          << number(c.noise) << " · " << c.pairs << " pairs · " << c.missing << " missing";
        for (auto &reason : c.reasons) {
            o << "<p>" << escape(reason) << "</p>";
        }
        o << "</article>";
    }
    for (auto &id : r.references) {
        o << "<p>Evidence " << escape(id) << "</p>";
    }
    return o.str() + "</body></html>";
}
} // namespace didpix::apps::benchmark
