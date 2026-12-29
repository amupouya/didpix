#include "kitti.hpp"
#include <algorithm>

namespace didpix::fmt::kitti {

using namespace detail;

// A read may end inside a token. Hold only the unfinished line between chunks and validate its
// length before delivery.
void detail::lines(io::Reader input, const Limits &limits, const Line &receive) {
    poll(limits);
    limit(input.remaining() > limits.bytes);
    if (!limits.chunk) {
        throw Invalid("chunk");
    }
    std::string line;
    size_t number = 0, rows = 0;
    auto finish = [&] {
        ++number;
        poll(limits);
        if (line.find_first_not_of(" \t\r") != line.npos) {
            limit(rows++ >= limits.rows);
            receive({line, number});
        }
        line.clear();
    };
    std::vector<std::byte> chunk(std::min<size_t>(limits.chunk, 65536));
    while (input.remaining()) {
        auto n = input.read(chunk, limits.stop);
        Text data(reinterpret_cast<const char *>(chunk.data()), n);
        while (!data.empty()) {
            auto end = data.find('\n');
            auto part = data.substr(0, end);
            limit(part.size() > limits.line - line.size());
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
    poll(limits);
}

size_t scan(io::Reader input, File file, const Receive &receive, const Limits &limits) {
    (void)profile(file.mode);
    Validate validate{file};
    size_t rows = 0;
    lines(input, limits, [&](Words w) {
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

Labels read(io::Reader input, File file, const Limits &limits) {
    Labels out{file, {}};
    (void)scan(input, file, [&](size_t, Row &&row) { out.rows.push_back(std::move(row)); }, limits);
    return out;
}

void Output::word(Text s) {
    if (!line.empty()) {
        line += ' ';
    }
    limit(line.size() > limits.line || s.size() > limits.line - line.size());
    line += s;
}

void Output::flush() {
    poll(limits);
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
    poll(limits);
    if (!limits.chunk) {
        throw Invalid("chunk");
    }
    line += '\n';
    limit(line.size() > limits.bytes - total - data.size());
    Text rest = line;
    while (!rest.empty()) {
        auto n = std::min(rest.size(), limits.chunk - data.size());
        data.append(rest.substr(0, n));
        rest.remove_prefix(n);
        if (data.size() == limits.chunk) {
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
