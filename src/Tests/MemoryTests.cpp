#include <ranges>
#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("It is possible to store data in the main memory") {
    // Arrange
    const uint8_t value1 = GENERATE(0x00, 0x01, 0xFF);
    const uint8_t value2 = GENERATE(0x00, 0x01, 0xFF);
    const uint16_t address1 = GENERATE(0x00, 0xFFF);
    const uint16_t address2 = GENERATE(0x01, 0xFFE);
    CAPTURE(value1, value2, address1, address2);

    Interpreter interpreter { createInterpreter() };

    // Act
    interpreter.memoryCell(address1) = value1;
    interpreter.memoryCell(address2) = value2;

    // Assert
    REQUIRE(interpreter.memoryCell(address1) == value1);
    REQUIRE(interpreter.memoryCell(address2) == value2);
}

TEST_CASE("If a not existing memory location is accessed, an exception is thrown") {
    // Arrange
    constexpr uint16_t address = 0x1000;

    Interpreter interpreter { createInterpreter() };

    // Act + Assert
    REQUIRE_THROWS_AS(interpreter.memoryCell(address), std::out_of_range);
}

TEST_CASE("It is possible to load a rom using ranges") {
    // Arrange
    const uint16_t dataSize = GENERATE(0xF, 0xFF, 0x800);
    const uint8_t startingValue = GENERATE(0x00, 0x0F);
    CAPTURE(dataSize, startingValue);

    Interpreter interpreter { createInterpreter() };
    const auto data =
            std::views::iota(uint16_t { 0 }, dataSize) |
            std::views::transform([startingValue](const uint16_t offset) {
                return static_cast<uint8_t>(startingValue + offset);
            }) |
            std::ranges::to<std::vector<uint8_t>>();

    // Act
    std::ranges::copy(data, interpreter.getDataRange().begin());

    // Assert
    CHECK_THAT(data, Catch::Matchers::RangeEquals(interpreter.getDataRange() | std::views::take(data.size())));
    REQUIRE(interpreter.memoryCell(0x200) == startingValue);
}
