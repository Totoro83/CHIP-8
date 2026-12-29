#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"
#include "catch2/generators/catch_generators_range.hpp"
#include <cstdint>
#include <random>
#include <ranges>
#include <vector>

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;
using namespace std::literals;

TEST_CASE("0xC*** instructions generate random numbers") {
    // Arrange
    const auto randomNumbers = GENERATE(std::vector { 0x01, 0x00, 0xFF, 0x0F },
                                        std::views::iota(0, 256) | std::ranges::to<std::vector>());
    size_t randomNumberIndex = 0;
    std::vector<uint8_t> returnedRandomNumbers;
    auto generatorFunction = [&] { return randomNumbers[randomNumberIndex++]; };
    auto mask = GENERATE(range(0x00, 0xFF));
    auto registerIndex = GENERATE(0x0, 0x1, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    CAPTURE(randomNumbers, mask, registerIndex);

    Interpreter interpreter { createInterpreter(generatorFunction) };

    // Act
    std::vector<AdditionalInstructionEffect> additionalEffects;
    for (size_t i = 0; i < randomNumbers.size(); ++i) {
        auto additionalEffect = interpreter.execute(0xC000 | registerIndex << 8 | mask);
        returnedRandomNumbers.push_back(interpreter.vxRegister(reg));
        additionalEffects.push_back(additionalEffect);
    }

    // Assert
    auto noAdditionalEffect = [](auto effect) {
        return effect == AdditionalInstructionEffect::None;
    };

    auto expectedValues = randomNumbers | std::views::transform([&](auto val) { return val & mask; });
    CHECK_THAT(returnedRandomNumbers, Catch::Matchers::RangeEquals(expectedValues));
    CHECK(std::ranges::all_of(additionalEffects, noAdditionalEffect));
}

TEST_CASE("Random generator state persists between instruction executions") {
    // Arrange
    auto generator = [value = uint8_t { 0 }] mutable { return value++; };
    Interpreter interpreter { createInterpreter(generator) };

    // Act
    interpreter.execute(0xC0FF);
    interpreter.execute(0xC0FF);

    // Assert
    CHECK(interpreter.vxRegister(VxRegister::V0) == 1);
}
