#include <gtest/gtest.h>
#include <chrono>
#include <cstdlib>
#include <iostream>

namespace {
/// Measure the test body together with fixture setup, teardown and assertions.
/// Keep discovery and process startup outside each sample.
class Scenario final : public testing::EmptyTestEventListener {
    using Clock = std::chrono::steady_clock;
    Clock::time_point start_;

public:
    void OnTestStart(const testing::TestInfo &) override { start_ = Clock::now(); }

    void OnTestEnd(const testing::TestInfo &test) override {
        const auto elapsed =
            std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - start_);
        const auto &result = *test.result();
        const auto status = result.Skipped() ? "skipped" : result.Passed() ? "passed" : "failed";
        std::cout << "DIDPIX_SAMPLE\t" << test.file() << '\t' << test.test_suite_name() << '.'
                  << test.name() << '\t' << elapsed.count() << '\t' << status << '\n';
    }
};
} // namespace

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    if (std::getenv("DIDPIX_SCENARIOS")) {
        auto &listeners = testing::UnitTest::GetInstance()->listeners();
        delete listeners.Release(listeners.default_result_printer());
        listeners.Append(new Scenario);
    }
    return RUN_ALL_TESTS();
}
