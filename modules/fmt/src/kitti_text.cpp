#include "kitti.hpp"
#include <algorithm>
namespace didpix::fmt::kitti {
using namespace detail;
void detail::lines(io::Reader input, const Limits &l, const Line &receive) {
    poll(l);
    limit(input.remaining() > l.bytes);
    if (!l.chunk) {
        throw Invalid("chunk");
    }
    std::string line;
    size_t number = 0, rows = 0;
    auto finish = [&] {
        ++number;
        poll(l);
        if (line.find_first_not_of(" \t\r") != line.npos) {
            limit(rows++ >= l.rows);
            receive({line, number});
        }
        line.clear();
    };
    std::vector<std::byte> chunk(std::min<size_t>(l.chunk, 65536));
    while (input.remaining()) {
        auto n = input.read(chunk, l.stop);
        Text data(reinterpret_cast<const char *>(chunk.data()), n);
        while (!data.empty()) {
            auto end = data.find('\n');
            auto part = data.substr(0, end);
            limit(part.size() > l.line - line.size());
            line += part;
            if (end == data.npos) {
                break;
            }
            finish();
            data.remove_prefix(end + 1);
        }
    }
    if (!line.empty()) {
        finish();
    }
    poll(l);
}
size_t scan(io::Reader input, File file, const Receive &receive, const Limits &l) {
    (void)profile(file.mode);
    Validate validate{file};
    size_t rows = 0;
    lines(input, l, [&](Words w) {
        Row r{};
        if (file.mode == Mode::tracking) {
            r.frame = w.number<uint64_t>("frame");
            r.track = w.number<int64_t>("track id");
        } else {
            r.frame = file.id;
        }
        r.label = w.next();
        r.truncated = w.number<double>("truncated");
        r.occluded = w.number<int>("occluded");
        r.alpha = w.number<double>("alpha");
        auto real = [&](Text name) { return w.number<double>(name); };
        r.pixels = {real("left"), real("top"), real("right"), real("bottom")};
        r.dimensions = {real("height"), real("width"), real("length")};
        r.bottom = {real("x"), real("y"), real("z")};
        r.yaw = real("rotation_y");
        if (w.rest.find_first_not_of(" \t\r") != Text::npos) {
            r.score = real("score");
        }
        if (!w.next().empty()) {
            throw Invalid("extra column", w.line);
        }
        validate.row(r, w.line);
        if (receive) {
            receive(w.line, std::move(r));
        }
        ++rows;
    });
    return rows;
}
Labels read(io::Reader input, File file, const Limits &l) {
    Labels out{file, {}};
    (void)scan(input, file, [&](size_t, Row &&row) { out.rows.push_back(std::move(row)); }, l);
    return out;
}
void Output::word(Text s) {
    if (!line.empty()) {
        line += ' ';
    }
    limit(line.size() > l.line || s.size() > l.line - line.size());
    line += s;
}
void Output::flush() {
    poll(l);
    if (sink && !data.empty()) {
        sink(std::as_bytes(std::span(data)));
    }
    total += data.size();
    data.clear();
    if (accepted) {
        *accepted = total;
    }
}
void Output::end() {
    poll(l);
    if (!l.chunk) {
        throw Invalid("chunk");
    }
    line += '\n';
    limit(line.size() > l.bytes - total - data.size());
    Text rest = line;
    while (!rest.empty()) {
        auto n = std::min(rest.size(), l.chunk - data.size());
        data.append(rest.substr(0, n));
        rest.remove_prefix(n);
        if (data.size() == l.chunk) {
            flush();
        }
    }
    line.clear();
}
void detail::labels(const Labels &labels, Output &out) {
    Validate validate{labels.file};
    size_t line = 0;
    for (auto &r : labels.rows) {
        if (!out.sink) {
            validate.row(r, ++line);
        }
        if (r.track) {
            out.number(r.frame);
            out.number(*r.track);
        }
        out.word(r.label);
        out.number(r.truncated);
        out.number(r.occluded);
        out.number(r.alpha);
        for (double n :
             {r.pixels.x1, r.pixels.y1, r.pixels.x2, r.pixels.y2, r.dimensions.height,
              r.dimensions.width, r.dimensions.length, r.bottom.x, r.bottom.y, r.bottom.z, r.yaw}) {
            out.number(n);
        }
        if (r.score) {
            out.number(*r.score);
        }
        out.end();
    }
}
} // namespace didpix::fmt::kitti
