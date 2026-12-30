# Review | Queue selection, review budgets, independent opinions, adjudication and audit
# sampling.
didpix_declare(apps.review data media ann scene eval img)

didpix_library(apps.review
    PUBLIC
        data.sample data.group ann.review ann.visibility scene.calib
        eval.match eval.overlap eval.confusion
    HEADERS
        include/didpix/apps/review/rules.hpp
        include/didpix/apps/review/stats.hpp
        include/didpix/apps/review/audit.hpp
        include/didpix/apps/review/decision.hpp
        include/didpix/apps/review/passes.hpp
        include/didpix/apps/review/spatial.hpp
        include/didpix/apps/review/match.hpp
        include/didpix/apps/review/resume.hpp
        include/didpix/apps/review/queue.hpp
        include/didpix/apps/review/rank.hpp
        include/didpix/apps/review/budget.hpp
        include/didpix/apps/review.hpp
        include/didpix/apps/review/scope.hpp
    SOURCES
        src/rules.cpp
        src/stats.cpp
        src/audit.cpp
        src/decision.cpp
        src/passes.cpp
        src/spatial.cpp
        src/match.cpp
        src/resume.cpp
        src/queue.cpp
        src/rank.cpp
        src/budget.cpp
        src/scope.cpp
    TESTS
        tests/rules.cpp
        tests/stats.cpp
        tests/audit.cpp
        tests/decision.cpp
        tests/passes.cpp
        tests/spatial.cpp
        tests/match.cpp
        tests/resume.cpp
        tests/queue.cpp
        tests/rank.cpp
        tests/budget.cpp
        tests/scope.cpp
)
