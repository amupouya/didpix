# Protocols, matching, ignore rules, thresholds, tie handling, metrics and evidence by source
# ID. Works on supplied observations without a runtime or database.
didpix_declare(eval ann geo mask scene)

didpix_declare(eval.metric)
didpix_library(eval.metric
    HEADERS include/didpix/eval/metric.hpp
    SOURCES src/metric.cpp
    TESTS tests/metric.cpp
)

didpix_declare(eval.confusion eval.metric)
didpix_library(eval.confusion
    PUBLIC eval.metric
    HEADERS include/didpix/eval/confusion.hpp
    SOURCES src/confusion.cpp
    TESTS tests/confusion.cpp
)

didpix_declare(eval.match eval.metric)
didpix_library(eval.match
    PUBLIC eval.metric
    HEADERS include/didpix/eval/match.hpp
    SOURCES src/match.cpp
    TESTS tests/match.cpp
)

didpix_declare(eval.curve eval.match)
didpix_library(eval.curve
    PUBLIC eval.match
    HEADERS include/didpix/eval/curve.hpp
    SOURCES src/curve.cpp
    TESTS tests/curve.cpp
)

didpix_declare(eval.overlap eval.match geo.boxes geo.obb geo.cuboids geo.polys)
didpix_library(eval.overlap
    PUBLIC eval.match geo.boxes geo.obb geo.cuboids geo.polys
    HEADERS include/didpix/eval/overlap.hpp
    SOURCES src/overlap.cpp
    TESTS tests/overlap.cpp
)

didpix_declare(eval.segment eval.match mask.runs mask.ops)
didpix_library(eval.segment
    PUBLIC eval.match mask.runs
    PRIVATE mask.ops
    HEADERS include/didpix/eval/segment.hpp
    SOURCES src/segment.cpp
    TESTS tests/segment.cpp
)

didpix_declare(eval.depth eval.metric scene.depth)
didpix_library(eval.depth
    PUBLIC eval.metric scene.depth
    HEADERS include/didpix/eval/depth.hpp
    SOURCES src/depth.cpp
    TESTS tests/depth.cpp
)

didpix_declare(eval.pose eval.metric geo.coords geo.frames)
didpix_library(eval.pose
    PUBLIC eval.metric geo.coords geo.frames
    HEADERS include/didpix/eval/pose.hpp
    SOURCES src/pose.cpp
    TESTS tests/pose.cpp
)

didpix_declare(eval.track eval.match scene.clock)
didpix_library(eval.track
    PUBLIC eval.match scene.clock
    HEADERS include/didpix/eval/track.hpp
    SOURCES src/track.cpp
    TESTS tests/track.cpp
)

didpix_declare(eval.threshold eval.curve)
didpix_library(eval.threshold
    PUBLIC eval.curve
    HEADERS include/didpix/eval/threshold.hpp
    SOURCES src/threshold.cpp
    TESTS tests/threshold.cpp
)

didpix_declare(eval.slice eval.match)
didpix_library(eval.slice
    PUBLIC eval.match
    HEADERS include/didpix/eval/slice.hpp
    SOURCES src/slice.cpp
    TESTS tests/slice.cpp
)

didpix_declare(eval.compare eval.slice)
didpix_library(eval.compare
    PUBLIC eval.slice
    HEADERS include/didpix/eval/compare.hpp
    SOURCES src/compare.cpp
    TESTS tests/compare.cpp
)
