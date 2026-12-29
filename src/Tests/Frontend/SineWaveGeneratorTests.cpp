#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"
#include <numbers>
#include <ranges>

import UI;

constexpr double floatMargin = 1e-6;

TEST_CASE("SineWaveGenerator scales samples and wraps its phase") {
    // Arrange
    const auto frequency = GENERATE(1.0, 2.0);
    const auto amplitude = GENERATE(1.0, 2.0);
    const auto phaseInQuarterTurns = GENERATE(0, 1, 2, 3);
    const auto gain = GENERATE(0.5, 1.0);
    CAPTURE(frequency, amplitude, phaseInQuarterTurns, gain);

    const auto sampleRate = 4 * frequency;
    const auto phase = phaseInQuarterTurns * std::numbers::pi / 2.0;

    ui::SineWaveGenerator generator { frequency, amplitude, phase, sampleRate };

    // Act
    std::vector<float> values(5);
    std::ranges::generate(values, [&generator, gain] { return generator.getNextSample(gain); });

    // Assert
    std::array expectedValues = { 0.0, amplitude * gain, 0.0, -amplitude * gain };

    const auto orderedExpectedValues = std::views::iota(0, static_cast<int>(values.size())) |
            std::views::transform([&](auto index) {
                const auto shiftedIndex = (index + phaseInQuarterTurns) % expectedValues.size();
                return expectedValues[shiftedIndex];
            });

    const auto approximatelyEqual = [](const float actual, const double expected) {
        return actual == Catch::Approx(expected).margin(floatMargin);
    };

    CHECK_THAT(values, Catch::Matchers::RangeEquals(orderedExpectedValues, approximatelyEqual));
}
