#pragma once
#include "lib.h"
#include "Student.h"

class SpeedTest {
    Method method;
    string dir;

public:
    static constexpr size_t SLOW_LIMIT = 100000;

    explicit SpeedTest(Method m = Method::Average, string directory = "files")
        : method(m), dir(std::move(directory)) {}

    void runAll(const vector<size_t> &sizes) const;
};
