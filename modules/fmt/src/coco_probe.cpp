#include "coco_json.hpp"

namespace didpix::fmt::coco {

namespace {

// A dataset wraps its annotation array in an object. A prediction file is
// the array itself. Only direct annotation fields count as task evidence.
struct Probe {
    std::optional<bool> dataset;
    bool images = false;
    bool categories = false;
    bool annotations = false;
    bool in_annotations = false;

    bool image_id = false;
    bool category_id = false;
    bool score = false;
    bool box = false;
    bool mask = false;
    bool points = false;
    bool segments = false;

    void observe(size_t depth, std::string_view name) {
        const size_t field_depth = dataset.value_or(false) ? 3 : 2;
        if (!in_annotations || depth != field_depth) {
            return;
        }
        image_id |= name == "image_id";
        category_id |= name == "category_id";
        score |= name == "score";
        box |= name == "bbox";
        mask |= name == "segmentation";
        points |= name == "keypoints";
        segments |= name == "segments_info";
    }

    void start(size_t depth, std::string_view name, bool object, size_t) {
        if (depth == 0) {
            dataset = object;
            in_annotations = !object;
        } else if (depth == 1 && dataset.value_or(false) && !object) {
            images |= name == "images";
            categories |= name == "categories";
            annotations |= name == "annotations";
            in_annotations = name == "annotations";
        }
        observe(depth, name);
    }

    void scalar(size_t depth, std::string_view name, size_t, size_t, std::string_view) {
        observe(depth, name);
    }

    void finish(size_t depth, std::string_view, size_t, size_t, size_t) {
        if (depth == 1 && dataset.value_or(false)) {
            in_annotations = false;
        }
    }

    bool has_geometry(Task task) const {
        switch (task) {
        case Task::panoptic:
            return segments;
        case Task::keypoints:
        case Task::poses:
            return points;
        case Task::masks:
            return mask;
        case Task::instances:
        case Task::boxes:
            return box;
        }
        return false;
    }

    Evidence evaluate(Task task, ResourceKey source, bool partial) const {
        const bool expects_dataset = !detail::results(task);
        const bool wrong_root = dataset && *dataset != expects_dataset;
        const bool wrong_segments = segments && task != Task::panoptic;
        const bool wrong_points = points && task != Task::keypoints && task != Task::poses;

        auto evidence = [&](Signal signal, const char *description) {
            return Evidence{profile(task).key, signal, source.id, 0, description};
        };
        // A prefix can rule out a task, but cannot confirm the entire document.
        if (wrong_root || wrong_segments || wrong_points) {
            return evidence(Signal::contradicts, "Incompatible task");
        }
        if (partial) {
            return evidence(Signal::missing, "Incomplete JSON prefix");
        }

        const bool envelope = expects_dataset ? images && categories && annotations : score;
        const bool references = image_id && (category_id || task == Task::panoptic);
        if (envelope && references && has_geometry(task)) {
            return evidence(Signal::structure, "Matching record fields");
        }
        return evidence(Signal::missing, "Need task-specific rows");
    }
};

} // namespace

std::vector<Evidence> probe(io::Reader input, ResourceKey source, const Limits &limits) {
    Probe seen;
    const bool partial = input.remaining() > limits.bytes;
    auto prefix = input.window({input.tell(), std::min(input.remaining(), limits.bytes)});
    try {
        detail::parse(prefix, source, limits, seen);
    } catch (const Invalid &error) {
        if (!partial || error.fault != Fault::syntax) {
            throw;
        }
    }

    constexpr std::array tasks = {Task::instances, Task::keypoints, Task::panoptic,
                                  Task::boxes,     Task::masks,     Task::poses};
    std::vector<Evidence> evidence;
    evidence.reserve(tasks.size());
    for (auto task : tasks) {
        evidence.push_back(seen.evaluate(task, source, partial));
    }
    return evidence;
}

} // namespace didpix::fmt::coco
