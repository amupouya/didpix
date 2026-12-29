#pragma once

#include <didpix/apps/converter/detect.hpp>

namespace didpix::apps::converter::test {

// Column-major runs mark (1,1), (1,2), (2,1) in a 4 x 4 grid.
inline constexpr std::string_view input = R"({"images":[
{"id":13,"file_name":"img/a.png","width":4,"height":4},
{"id":14,"file_name":"b.png","width":100,"height":80},
{"id":15,"file_name":"empty.png","width":4,"height":4}],
"categories":[{"id":91,"name":"part"}],"annotations":[
{"id":85,"image_id":13,"category_id":91,"bbox":[0,0,4,4],"segmentation":{"size":[4,4],"counts":[5,2,2,1,6]}},
{"id":12,"image_id":14,"category_id":91,"bbox":[40,20,20,40]}]})";

inline Source source(std::string_view text = input) {
    return Source(io::Reader(std::as_bytes(std::span(text))), {10, 7});
}

inline Request request(uint64_t image = 13) {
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

inline Mapping mapping() {
    return Mapping({3, 1}, {11, 91});
}

inline Detection prepare(uint64_t image = 13) {
    return detect(source(), mapping(), request(image));
}
} // namespace didpix::apps::converter::test
