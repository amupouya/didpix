# Evaluator | Measure saved evidence under an explicit protocol and a fixed cohort.
didpix_declare(apps.evaluator data eval ann scene)

didpix_library(apps.evaluator
    PUBLIC
        data.sample eval.metric eval.match eval.curve eval.overlap eval.confusion
        eval.segment eval.depth eval.pose eval.track eval.slice eval.threshold eval.compare
    HEADERS
        include/didpix/apps/evaluator.hpp
        include/didpix/apps/evaluator/roster.hpp
        include/didpix/apps/evaluator/protocol.hpp
        include/didpix/apps/evaluator/evidence.hpp
        include/didpix/apps/evaluator/detect.hpp
        include/didpix/apps/evaluator/curve.hpp
        include/didpix/apps/evaluator/confusion.hpp
        include/didpix/apps/evaluator/segment.hpp
        include/didpix/apps/evaluator/depth.hpp
        include/didpix/apps/evaluator/pose.hpp
        include/didpix/apps/evaluator/track.hpp
        include/didpix/apps/evaluator/slice.hpp
        include/didpix/apps/evaluator/threshold.hpp
        include/didpix/apps/evaluator/compare.hpp
    SOURCES
        src/roster.cpp
        src/protocol.cpp
        src/evidence.cpp
        src/detect.cpp
        src/curve.cpp
        src/confusion.cpp
        src/segment.cpp
        src/depth.cpp
        src/pose.cpp
        src/track.cpp
        src/slice.cpp
        src/threshold.cpp
        src/compare.cpp
    TESTS
        tests/roster.cpp
        tests/protocol.cpp
        tests/evidence.cpp
        tests/detect.cpp
        tests/curve.cpp
        tests/confusion.cpp
        tests/segment.cpp
        tests/depth.cpp
        tests/pose.cpp
        tests/track.cpp
        tests/slice.cpp
        tests/threshold.cpp
        tests/compare.cpp
)
