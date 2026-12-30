#include <didpix/apps/playground/preset.hpp>

#include <charconv>
#include <cmath>
#include <limits>

namespace didpix::apps::playground {

namespace {

struct Writer {
    std::string text;
    size_t limit;

    void token(std::string_view value) {
        if (value.size() >= limit - text.size()) {
            throw std::length_error("Preset byte limit");
        }
        text.append(value);
        text += ' ';
    }

    template <class T>
    void number(T value) {
        if constexpr (std::is_floating_point_v<T>) {
            if (!std::isfinite(value)) {
                throw std::invalid_argument("Nonfinite preset parameter");
            }
        }
        char bytes[64];
        auto [end, error] = std::to_chars(bytes, bytes + sizeof(bytes), +value);
        if (error != std::errc{}) {
            throw std::range_error("Preset number too long");
        }
        token({bytes, static_cast<size_t>(end - bytes)});
    }

    template <class... T>
    void write(std::string_view name, T... values) {
        token(name);
        (number(values), ...);
    }

    void line() { text.back() = '\n'; }
};

struct Encode {
    Writer &w;

    void operator()(pipe::Crop a) const { w.write("crop", a.left, a.top); }

    void operator()(pipe::Resize) const { w.token("resize"); }

    void operator()(pipe::Letterbox) const { w.token("letterbox"); }

    void operator()(pipe::Pad a) const { w.write("pad", a.left, a.top); }

    void operator()(pipe::Reflect a) const { w.write("flip", a.horizontal, a.vertical); }

    void operator()(pipe::Orient a) const { w.write("orient", a.exif); }

    void operator()(const pipe::Project &a) const {
        w.token("project");
        for (double v : a.map.matrix()) {
            w.number(v);
        }
    }

    void operator()(pipe::Color) const { w.token("color"); }

    void operator()(pipe::Blur a) const { w.write("blur", a.size, a.sigma); }

    void operator()(pipe::Sharpen a) const { w.write("sharpen", a.size, a.amount, a.sigma); }

    void operator()(pipe::Canny a) const { w.write("canny", a.low, a.high, a.aperture, a.l2); }

    void operator()(pipe::Saturation a) const { w.write("saturation", a.factor); }

    void operator()(pipe::Equalize) const { w.token("equalize"); }

    void operator()(pipe::Threshold a) const {
        w.write("threshold", int(a.method), a.cutoff, a.invert);
    }

    void operator()(pipe::Morphology a) const {
        w.write("morph", int(a.operation), a.width, a.height, int(a.element), a.iterations);
    }

    void operator()(const pipe::Tone &a) const {
        if (a.curves.size() > 3) {
            throw std::invalid_argument("Too many tone curves");
        }
        w.write("tone", a.curves.size());
        for (auto &curve : a.curves) {
            for (auto v : curve) {
                w.number(v);
            }
        }
    }

    void operator()(const Warp &a) const {
        w.write("warp", a.width, a.height, int(a.sampling.method), int(a.sampling.border));
        for (auto v : a.sampling.fill) {
            w.number(v);
        }
        std::visit(*this, a.operation);
    }

    void operator()(const Effect &a) const {
        w.write("effect", a.target ? int(*a.target) : -1);
        std::visit(*this, a.operation);
    }

    void operator()(const pipe::Packing &a) const {
        if (a.channels.size() > 4) {
            throw std::invalid_argument("Too many output channels");
        }
        w.write("pack", int(a.axes), a.channels.size());
        for (auto c : a.channels) {
            w.number(c.index);
            w.number(c.scale);
            w.number(c.bias);
        }
    }
};

struct Reader {
    std::string_view text;

    std::string_view token() {
        constexpr auto whitespace = " \r\n\t";
        auto start = text.find_first_not_of(whitespace);
        if (start == text.npos) {
            text = {};
            return {};
        }
        text.remove_prefix(start);
        auto word = text.substr(0, text.find_first_of(whitespace));
        text.remove_prefix(word.size());
        return word;
    }

    template <class T = int>
    T number() {
        auto word = token();
        if (word.empty()) {
            throw std::invalid_argument("Truncated preset");
        }
        T v{};
        auto end = word.data() + word.size();
        auto [next, error] = std::from_chars(word.data(), end, v);
        if (error != std::errc{} || next != end || !std::isfinite(v)) {
            throw std::invalid_argument("Malformed preset number");
        }
        return v;
    }

    template <class E>
    E code(E last) {
        auto v = number<unsigned>();
        if (v > static_cast<unsigned>(last)) {
            throw std::invalid_argument("Unknown preset code");
        }
        return static_cast<E>(v);
    }

    pipe::Warp warp() {
        auto name = token();
        if (name == "crop") {
            return pipe::Crop{number(), number()};
        }
        if (name == "resize") {
            return pipe::Resize{};
        }
        if (name == "letterbox") {
            return pipe::Letterbox{};
        }
        if (name == "pad") {
            return pipe::Pad{number(), number()};
        }
        if (name == "flip") {
            return pipe::Reflect{code(true), code(true)};
        }
        if (name == "orient") {
            return pipe::Orient{number()};
        }
        if (name == "project") {
            geo::Map2::Matrix m;
            for (auto &v : m) {
                v = number<double>();
            }
            return pipe::Project{geo::Map2(m)};
        }
        throw std::invalid_argument("Unknown warp");
    }

    pipe::Effect effect() {
        auto name = token();
        if (name == "color") {
            return pipe::Color{};
        }
        if (name == "blur") {
            return pipe::Blur{number(), number<double>()};
        }
        if (name == "sharpen") {
            return pipe::Sharpen{number(), number<double>(), number<double>()};
        }
        if (name == "canny") {
            return pipe::Canny{number<double>(), number<double>(), number(), code(true)};
        }
        if (name == "saturation") {
            return pipe::Saturation{number<double>()};
        }
        if (name == "equalize") {
            return pipe::Equalize{};
        }
        if (name == "threshold") {
            return pipe::Threshold{code(img::Threshold::triangle), number<double>(), code(true)};
        }
        if (name == "morph") {
            return pipe::Morphology{code(img::Morph::black_hat), number(), number(),
                                    code(img::Element::ellipse), number()};
        }
        if (name == "tone") {
            pipe::Tone op;
            op.curves.resize(code(3u));
            for (auto &curve : op.curves) {
                for (auto &v : curve) {
                    v = number<std::uint8_t>();
                }
            }
            return op;
        }
        throw std::invalid_argument("Unknown effect");
    }

    Operation operation() {
        auto kind = token();
        if (kind == "warp") {
            int w = number(), h = number();
            pipe::Sampling s{code(img::Sample::lanczos), code(img::Border::reflect)};
            for (auto &v : s.fill) {
                v = number<double>();
            }
            return Warp{warp(), w, h, s};
        }
        if (kind == "effect") {
            int target = number();
            if (target < -1 || target > int(img::Format::ycrcb)) {
                throw std::invalid_argument("Unknown color target");
            }
            Effect e{effect()};
            if (target >= 0) {
                e.target = static_cast<img::Format>(target);
            }
            return e;
        }
        if (kind == "pack") {
            pipe::Packing p{code(img::Axes::chw), {}};
            p.channels.resize(code(4u));
            for (auto &c : p.channels) {
                c = {number(), number<float>(), number<float>()};
            }
            return p;
        }
        throw std::invalid_argument("Unknown recipe operation");
    }
};

} // namespace

std::string save(const Recipe &recipe, size_t limit) {
    Writer w{{}, limit};
    auto version = recipe.version();
    w.write("DPPLAY", 1, version.id, version.revision, recipe.steps().size());
    w.line();
    for (auto &step : recipe.steps()) {
        w.number(step.id);
        w.number(step.enabled);
        std::visit(Encode{w}, step.operation);
        w.line();
    }
    return std::move(w.text);
}

Recipe load(std::string_view text, size_t max_steps, size_t max_bytes) {
    if (text.size() > max_bytes) {
        throw std::length_error("Preset byte limit");
    }
    Reader r{text};
    if (r.token() != "DPPLAY" || r.number() != 1) {
        throw std::invalid_argument("Unsupported preset version");
    }
    data::Version version{r.number<data::Id>(), r.number<data::Id>()};
    auto count = r.number<size_t>();
    if (count > max_steps || count > text.size()) {
        throw std::length_error("Preset stage limit");
    }
    std::vector<Step> steps;
    steps.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        auto id = r.number<data::Id>();
        bool enabled = r.code(true);
        steps.push_back({id, r.operation(), enabled});
    }
    if (!r.token().empty()) {
        throw std::invalid_argument("Trailing preset content");
    }
    return Recipe(version, std::move(steps), max_steps);
}

} // namespace didpix::apps::playground
