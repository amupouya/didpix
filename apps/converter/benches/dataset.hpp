#pragma once
#include <didpix/apps/converter/detect.hpp>

namespace didpix::apps::converter::workload {

// Use a non-square image and a non-contiguous category ID. Each annotation
// has known normalized coordinates (0.5, 0.5, 0.2, 0.5) in output class 1.
inline std::string instances(unsigned images, unsigned per_image) {
    std::string text = R"({"images":[)";
    for (unsigned i = 0; i < images; ++i) {
        if (i) {
            text += ",";
        }
        auto id = std::to_string(i + 1);
        text += R"({"id":)" + id + R"(,"file_name":")" + id + R"(.png","width":100,"height":80})";
    }
    text += R"(],"categories":[{"id":91,"name":"part"}],"annotations":[)";
    for (unsigned i = 0; i < images * per_image; ++i) {
        if (i) {
            text += ",";
        }
        text += R"({"id":)" + std::to_string(i + 1) + R"(,"image_id":)" +
                std::to_string(i / per_image + 1) + R"(,"category_id":91,"bbox":[40,20,20,40]})";
    }
    return text + "]}";
}

inline Request request(uint64_t image) {
    return {{{{5, image + 100}, 2}, image},
            std::to_string(image) + ".txt",
            {fmt::yolo::profile(fmt::yolo::Task::detect).key,
             {10, 7},
             {2, 1},
             {3, 1},
             {4, 1},
             {5, 1},
             "edges",
             {{6, 1}}}};
}
} // namespace didpix::apps::converter::workload
