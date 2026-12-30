#include <didpix/apps/probe/report.hpp>
#include <iomanip>
#include <sstream>

namespace didpix::apps::probe {

namespace {
template <class T>
void array(std::ostream &out, const T &v) {
    out << '[';
    bool comma = false;
    for (auto x : v) {
        if (comma) {
            out << ',';
        }
        out << x;
        comma = true;
    }
    out << ']';
}
} // namespace

Report analyze(img::View source, Capture c, size_t item, const Search &options) {
    auto measured = inspect(c, options.stop);
    auto result = infer(source, c, item, options);
    auto evidence = result.unique()    ? Evidence::estimated
                    : result.plausible ? Evidence::ambiguous
                                       : Evidence::unknown;
    return {std::move(measured), item, evidence, std::move(result)};
}

std::string summary(const Report &r, size_t limit) {
    constexpr std::array types{"bool", "u8",  "i8",  "u16",  "i16", "u32", "i32",
                               "u64",  "i64", "f16", "bf16", "f32", "f64"};
    constexpr std::array status{"unknown", "ambiguous", "estimated"};
    constexpr std::array next{"none",     "color", "aspect",     "detail",
                              "contrast", "axes",  "unsupported"};
    constexpr std::array axes{"HW", "HWC", "CHW", "NHWC", "NCHW"};
    constexpr std::array modes{"stretch", "letterbox", "center"};
    constexpr std::array kernels{"nearest", "linear", "cubic", "area", "lanczos"};
    auto &m = r.measured;
    std::ostringstream s;
    s.imbue(std::locale::classic());
    s << std::setprecision(17) << "{\"measured\":{\"shape\":";
    array(s, m.shape);
    s << ",\"dtype\":\"" << types.at(size_t(m.dtype)) << "\",\"finite\":" << m.stats.finite
      << ",\"nan\":" << m.stats.nan
      << ",\"infinite\":" << (m.stats.negative_inf + m.stats.positive_inf)
      << "},\"item\":" << r.item << ",\"status\":\"" << status.at(size_t(r.evidence))
      << "\",\"plausible\":" << r.estimates.plausible << ",\"next\":\""
      << next.at(size_t(r.estimates.next)) << "\"";
    if (auto c = r.estimates.unique()) {
        auto &g = c->geometry;
        auto &f = c->transform;
        s << ",\"estimate\":{\"axes\":\"" << axes.at(size_t(c->layout.axes)) << "\",\"mode\":\""
          << modes.at(size_t(g.mode)) << "\",\"sampling\":\"" << kernels.at(size_t(c->kernel))
          << "\",\"resized\":[" << g.resized.width << ',' << g.resized.height << "],\"origin\":["
          << g.x << ',' << g.y << "],\"order\":";
        array(s, f.order);
        s << ",\"scale\":";
        array(s, f.scale);
        s << ",\"offset\":";
        array(s, f.offset);
        if (f.padding) {
            s << ",\"padding\":";
            array(s, *f.padding);
        }
        s << ",\"error\":" << f.error << "}";
    }
    s << "}";
    if (s.view().size() > limit) {
        throw std::length_error("Report size");
    }
    return std::move(s).str();
}

std::string summary(const Check &c) {
    constexpr std::array verdicts{"pass", "changed", "wrong_source", "wrong_revision", "missing"};
    std::ostringstream s;
    s.imbue(std::locale::classic());
    s << "{\"verdict\":\"" << verdicts.at(size_t(c.verdict)) << "\"";
    if (c.delta) {
        auto &d = *c.delta;
        s << std::boolalpha << ",\"shape_changed\":" << d.shape << ",\"dtype_changed\":" << d.dtype
          << ",\"extra_divide_255\":" << d.extra_divide_255;
        if (d.values) {
            s << ",\"mismatches\":" << d.values->mismatches;
        }
    }
    s << "}";
    return std::move(s).str();
}

} // namespace didpix::apps::probe
