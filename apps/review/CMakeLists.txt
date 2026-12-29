# Review | Queue selection, review budgets, independent opinions, adjudication and audit
# sampling.
didpix_declare(apps.review data media ann scene eval img)

didpix_library(apps.review
    PUBLIC
        data.sample data.group ann.review ann.visibility scene.calib
        eval.match eval.overlap eval.confusion
    HEADERS
        include/didpix/apps/review/budget.hpp
        include/didpix/apps/review.hpp
        include/didpix/apps/review/scope.hpp
    SOURCES
        src/budget.cpp
        src/scope.cpp
    TESTS
        tests/budget.cpp
        tests/scope.cpp
)
