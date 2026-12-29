#include <algorithm>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"

import UI;

namespace {
    double SmoothStep(double value) {
        value = std::clamp(value, 0.0, 1.0);
        return value * value * (3.0 - 2.0 * value);
    };

    double SmoothStep(const double start, const double target, const double value) {
        return std::lerp(start, target, SmoothStep(value));
    }
}

TEST_CASE("CubicEaseInOut follows a cubic curve and reaches its target") {
    const size_t steps = GENERATE(4, 10);
    const double start = GENERATE(0.0, 0.5, 1.0);
    const double target = GENERATE(1.0, 0.5, 0.0);
    CAPTURE(steps, start, target);

    ui::CubicEaseInOut easing { steps };

    easing.jumpTo(start);

    for (int step = 1; step <= steps + 1; ++step) {
        INFO("step: " << step);
        const auto expected = SmoothStep(start, target, step / static_cast<double>(steps));
        CHECK(easing.getNextValue(target) == Catch::Approx(expected));
    }
}
