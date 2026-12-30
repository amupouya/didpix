#include <didpix/apps/debugger/timeline.hpp>

#include <algorithm>

namespace didpix::apps::debugger {

Timeline::Timeline(Capture capture) : capture_(std::move(capture)) {
    for (size_t i = 0; i < size(); ++i) {
        auto &e = entry(i).event;
        index_.emplace(Port{e.stage, e.port}, i);
    }
}

std::optional<size_t> Timeline::find(Port port) const {
    auto it = index_.find(port);
    if (it == index_.end()) {
        return {};
    }
    return it->second;
}

const pipe::Entry &Timeline::entry(size_t row) const & {
    if (row >= size()) {
        throw std::out_of_range("Unknown trace row");
    }
    return capture_.trace().entries()[row];
}

Route Timeline::route(Port port, std::stop_token stop) const {
    auto last = find(port);
    if (!last) {
        return {{}, {}, true};
    }
    Route out;
    std::vector<bool> selected(*last + 1);
    selected[*last] = true;
    for (size_t i = selected.size(); i-- > 0;) {
        if (stop.stop_requested()) {
            throw data::Cancelled();
        }
        if (!selected[i]) {
            continue;
        }
        auto &e = entry(i).event;
        out.rows.push_back(i);
        out.incomplete |= e.gap;
        for (auto wire : e.inputs) {
            if (!wire.node) {
                out.inputs.push_back(wire.port);
                continue;
            }
            auto parent = find({*wire.node, wire.port});
            if (!parent || *parent >= i) {
                out.incomplete = true;
            } else {
                selected[*parent] = true;
            }
        }
    }
    std::ranges::reverse(out.rows);
    std::ranges::sort(out.inputs);
    out.inputs.erase(std::ranges::unique(out.inputs).begin(), out.inputs.end());
    return out;
}

std::optional<tensor::View> Timeline::view(size_t row) const & {
    auto &record = entry(row);
    auto type = dtype(record.event.dtype);
    if (record.capture != pipe::Capture::stored || !type) {
        return {};
    }
    tensor::Layout layout(record.event.shape);
    auto item = tensor::width(*type);
    if (record.bytes.size() % item || record.bytes.size() / item != layout.size()) {
        throw std::invalid_argument("Checkpoint byte count mismatch");
    }
    return tensor::View(record.bytes, *type, std::move(layout));
}

std::optional<img::View> Timeline::image(size_t row) const & {
    auto format = context(row).format;
    auto pixel = view(row);
    if (!format || !pixel) {
        return {};
    }
    return img::View(*pixel, *format);
}

} // namespace didpix::apps::debugger
