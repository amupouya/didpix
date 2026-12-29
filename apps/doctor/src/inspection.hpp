#pragma once

#include <didpix/apps/doctor/report.hpp>
#include <exception>

namespace didpix::apps::doctor {

/// A failed loader or exhausted budget must not leave a passing partial scan.
class Inspection {
public:
    Inspection(Report &report, Check check, std::size_t rows) : report_(report) {
        report_.begin(check, rows);
    }

    Inspection(const Inspection &) = delete;
    Inspection &operator=(const Inspection &) = delete;

    ~Inspection() {
        if (std::uncaught_exceptions() > exceptions_) {
            report_.incomplete();
        }
    }

private:
    Report &report_;
    int exceptions_ = std::uncaught_exceptions();
};

} // namespace didpix::apps::doctor
