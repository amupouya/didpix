#include <didpix/apps/debugger/capture.hpp>

#include <didpix/tensor/copy.hpp>
#include <algorithm>
#include <array>

namespace didpix::apps::debugger {

namespace {
constexpr std::array<std::string_view, 13> names{"bool", "u8",  "i8",  "u16",  "i16", "u32", "i32",
                                                 "u64",  "i64", "f16", "bf16", "f32", "f64"};

void validate(const Session &session, const pipe::Event &event) {
    for (auto origin : event.sources) {
        (void)session.source(origin);
    }
    for (auto &wire : event.inputs) {
        if (!wire.node) {
            (void)session.input(wire.port);
        }
    }
    for (auto &change : event.changes) {
        (void)session.source(change.object.origin);
    }
}

void charge(const ann::Geometry &shape, data::Limits limits, size_t &bytes) {
    auto add = [&](auto &v) {
        limits.check();
        limits.charge(bytes, v.size(), sizeof(v[0]));
    };
    std::visit(
        [&](auto &g) {
            using G = std::decay_t<decltype(g)>;
            if constexpr (std::is_same_v<G, geo::Polys>) {
                add(g);
                for (auto &p : g) {
                    add(p.shell);
                    add(p.holes);
                    for (auto &h : p.holes) {
                        add(h);
                    }
                }
            } else if constexpr (std::is_same_v<G, ann::Region>) {
                auto runs = g.cells.spans();
                add(runs);
            } else if constexpr (std::is_same_v<G, ann::Selection>) {
                add(g.ids);
            } else if constexpr (requires {
                                     g.size();
                                     g[0];
                                 }) {
                add(g);
            }
        },
        shape);
}

size_t measure(const Session &session, Context &context, data::Limits limits) {
    size_t bytes = 0;
    limits.charge(bytes, 1, sizeof(Context));
    limits.charge(bytes, context.axes.size(), 1);
    limits.charge(bytes, context.unit.size(), 1);
    if (context.labels) {
        limits.charge(bytes, context.labels->size(), sizeof(Label));
        std::vector<pipe::Element> objects;
        objects.reserve(context.labels->size());
        for (auto &l : *context.labels) {
            limits.check();
            (void)session.source(l.source);
            charge(l.shape.geometry, limits, bytes);
            objects.push_back({l.source, l.shape.object.id});
        }
        std::ranges::sort(objects);
        auto n = size_t(std::ranges::unique(objects).begin() - objects.begin());
        if (context.objects && context.objects != n) {
            throw std::invalid_argument("Label count mismatch");
        }
        context.objects = n;
    }
    return bytes;
}
} // namespace

std::string_view name(tensor::DType t) {
    return names.at(size_t(t));
}

std::optional<tensor::DType> dtype(std::string_view text) {
    auto it = std::ranges::find(names, text);
    if (it == names.end()) {
        return {};
    }
    return tensor::DType(it - names.begin());
}

Capture::Capture(Session s, Budget b)
    : session_(std::move(s)), details_(b.details), capture_bytes_(b.trace.capture_bytes),
      trace_(std::move(b.trace)) {}

Capture Capture::adopt(Session session, pipe::Trace trace) {
    Capture result(std::move(session));
    for (auto &entry : trace.entries()) {
        validate(result.session_, entry.event);
    }
    result.contexts_.resize(trace.entries().size());
    result.trace_ = std::move(trace);
    result.sealed_ = true;
    return result;
}

bool Capture::record(pipe::Event e, std::optional<tensor::View> payload, Context ctx,
                     pipe::Capture state, std::stop_token stop) {
    if (sealed_ || truncated() || !trace_.enabled()) {
        return false;
    }
    validate(session_, e);
    const bool selected = trace_.selects(e.stage);
    ctx.oversized = false;
    if (!selected || state != pipe::Capture::stored) {
        ctx.labels.reset();
    }
    size_t used = 0;
    try {
        used = measure(session_, ctx, {.bytes = details_, .stop = stop});
    } catch (const std::length_error &) {
        truncated_ = true;
        return false;
    }
    size_t gather = 0;
    std::span<const std::byte> bytes;
    if (payload) {
        auto &view = *payload;
        if (ctx.format) {
            (void)img::View(view, *ctx.format);
        }
        e.shape = view.layout().shape();
        e.dtype = name(view.dtype());
        if (selected && state == pipe::Capture::stored) {
            if (view.layout().compact()) {
                bytes = view.flat();
            } else if (view.layout().size() > capture_bytes_ / tensor::width(view.dtype())) {
                // Broadcast layouts can have a tiny footprint but a huge logical payload.
                ctx.oversized = true;
                state = pipe::Capture::uncaptured;
            } else {
                gather = view.layout().bytes(view.dtype());
            }
        }
    }
    if (!ctx.axes.empty() && ctx.axes.size() != e.shape.size()) {
        throw std::invalid_argument("Axis rank mismatch");
    }
    if (ctx.labels && !payload && selected && state == pipe::Capture::stored) {
        state = pipe::Capture::uncaptured;
    }
    contexts_.push_back(std::move(ctx));
    try {
        // The trace admits the event before gathering any strided data.
        auto write = [&](std::span<std::byte> dest) {
            tensor::Writable out(dest, payload->dtype(), tensor::Layout(payload->layout().shape()));
            tensor::copy(*payload, out, stop);
        };
        const bool recorded = gather ? trace_.record_into(std::move(e), gather, write, stop)
                                     : trace_.record(std::move(e), bytes, state, stop);
        if (recorded) {
            details_ -= used;
            return true;
        }
    } catch (...) {
        contexts_.pop_back();
        throw;
    }
    contexts_.pop_back();
    return false;
}

Capture Capture::adopt(Session session, pipe::Trace trace, const pipe::Plan &plan) {
    auto c = adopt(std::move(session), std::move(trace));
    auto entries = c.trace_.entries();
    size_t i = 0;
    for (auto &step : plan.steps()) {
        auto &node = plan.graph().recipe().nodes[step.node];
        for (auto &port : node.outputs) {
            if (i == entries.size()) {
                return c;
            }
            auto &event = entries[i].event;
            if (event.stage != node.id || event.port != port.id ||
                event.operation != node.operation) {
                throw std::invalid_argument("Trace and run schedule disagree");
            }
            auto &ctx = c.contexts_[i++];
            ctx.axes = port.type.axes;
            ctx.frame = port.type.frame;
            ctx.unit = port.type.unit;
            if (port.type.kind == pipe::Kind::image && ctx.axes == "HW") {
                ctx.format = img::Format::gray;
            }
        }
    }
    if (i != entries.size()) {
        throw std::invalid_argument("Unexpected output in trace");
    }
    return c;
}
} // namespace didpix::apps::debugger
