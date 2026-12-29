#include <didpix/fmt/oid.hpp>
#include <rapidjson/reader.h>
#include <rapidjson/memorystream.h>
#include <system_error>
#include <algorithm>

namespace didpix::fmt::oid {

namespace {

namespace rj = rapidjson;

/// JSON key order is immaterial. Reserve a node at object entry and resolve
/// its label later, so children may legally precede their parent's name.
struct Tree : rj::BaseReaderHandler<rj::UTF8<>, Tree> {
    const Limits &limits;
    std::vector<Node> nodes;

    struct Level {
        size_t node;
        unsigned seen = 0, key = 0;
        bool array = false;
    };

    std::vector<Level> stack;

    explicit Tree(const Limits &bounds) : limits(bounds) {}

    bool Default() { return false; }

    bool StartObject() {
        if (limits.stop.stop_requested()) {
            throw std::system_error(std::make_error_code(std::errc::operation_canceled));
        }
        if (stack.size() >= limits.depth || nodes.size() >= limits.rows) {
            throw std::length_error("Open Images hierarchy");
        }
        if (stack.empty()) {
            nodes.push_back({{}, Edge::root, {}});
        } else {
            auto &p = stack.back();
            if (!p.array) {
                return false;
            }
            nodes.push_back({{}, p.key == 2 ? Edge::subcategory : Edge::part, p.node});
        }
        stack.push_back({nodes.size() - 1});
        return true;
    }

    bool Key(const char *data, rj::SizeType n, bool) {
        Text k(data, n);
        auto &p = stack.back();
        p.key = k == "LabelName" ? 1 : k == "Subcategory" ? 2 : k == "Part" ? 4 : 0;
        if (!p.key || (p.key & p.seen)) {
            return false;
        }
        p.seen |= p.key;
        return true;
    }

    bool String(const char *data, rj::SizeType n, bool) {
        if (stack.empty() || stack.back().key != 1 || !n ||
            Text(data, n).find('\0') != Text::npos) {
            return false;
        }
        if (n > limits.field) {
            throw std::length_error("Open Images label");
        }
        nodes[stack.back().node].label.assign(data, n);
        return true;
    }

    bool StartArray() {
        if (stack.empty() || stack.back().key < 2 || stack.back().array) {
            return false;
        }
        stack.back().array = true;
        return true;
    }

    bool EndArray(rj::SizeType) {
        stack.back().array = false;
        return true;
    }

    bool EndObject(rj::SizeType) {
        if (nodes[stack.back().node].label.empty()) {
            return false;
        }
        stack.pop_back();
        return true;
    }
};

} // namespace

std::vector<Node> hierarchy(io::Reader input, const Limits &limits) {
    if (input.remaining() > limits.bytes) {
        throw std::length_error("Open Images hierarchy size");
    }
    auto data = input.take(input.remaining(), limits.tree, limits.stop);
    if (data.empty() || std::ranges::find(data, std::byte{}) != data.end()) {
        throw Invalid("hierarchy");
    }
    rj::MemoryStream stream(reinterpret_cast<const char *>(data.data()), data.size());
    rj::Reader reader;
    Tree tree(limits);
    if (!reader.Parse<rj::kParseIterativeFlag | rj::kParseValidateEncodingFlag>(stream, tree)) {
        throw Invalid("hierarchy");
    }
    for (size_t i = 0; i < tree.nodes.size(); ++i) {
        auto &node = tree.nodes[i];
        for (auto p = node.parent; p; p = tree.nodes[*p].parent) {
            if (node.label == tree.nodes[*p].label) {
                throw Invalid("cyclic hierarchy", i);
            }
        }
    }
    return std::move(tree.nodes);
}

} // namespace didpix::fmt::oid
