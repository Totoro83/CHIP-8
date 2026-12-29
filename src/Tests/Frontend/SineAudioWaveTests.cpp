#include <algorithm>
#include <generator>
#include <numbers>
#include <ranges>
#include <vector>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

import UI;

namespace {
    [[nodiscard]] bool itIsMonotone(const auto& collection, auto property) noexcept {
        return std::ranges::adjacent_find(collection, property) == collection.end();
    }

    [[nodiscard]] decltype(auto) toAbsValues(const auto& collection) noexcept {
        return collection | std::views::transform([](const float value) { return std::abs(value); });
    }
}

TEST_CASE("SineAudioWave fades in and out and reports silence") {
    ui::SineAudioWave wave { 1.0, 1.0, std::numbers::pi / 2, 2.0, 2 };

    SECTION("It is initially silent") {
        // Assert
        CHECK(wave.isSilent());
    }

    SECTION("It progresses through full audio after the right number of samples") {
        // Arrange
        std::vector<float> samples(2);

        // Act
        std::ranges::generate(samples, [&] { return wave.getNextSample(true); });

        // Assert
        CHECK_FALSE(wave.isSilent());

        auto absSamples = toAbsValues(samples);
        CHECK(itIsMonotone(absSamples, std::greater_equal { }));
        CHECK(absSamples[absSamples.size() - 1] == Catch::Approx(1));
    }

    SECTION("It progresses through silence after the right number of samples") {
        // Arrange

        // Set is as full volume
        for (int i = 0; i < 2; ++i) {
            wave.getNextSample(true);
        }

        std::vector<float> samples(2);

        // Act
        std::ranges::generate(samples, [&] { return wave.getNextSample(false); });

        // Assert
        CHECK(wave.isSilent());

        auto absSamples = toAbsValues(samples);
        CHECK(itIsMonotone(absSamples, std::less_equal { }));
        CHECK(absSamples[absSamples.size() - 1] == Catch::Approx(0));
    }
}
