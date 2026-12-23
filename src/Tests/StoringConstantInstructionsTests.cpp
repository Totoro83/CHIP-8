#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/generators/catch_generators_range.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("Constant instruction tests") {
    const uint8_t initialValue = GENERATE(0x00, 0x10);
    const auto registerIndex = GENERATE(range(0, 15));
    const auto reg = static_cast<VxRegister>(registerIndex);
    CAPTURE(initialValue, registerIndex);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(reg) = initialValue;

    SECTION("0x6*** instructions set the value chosen on the right register") {
        // Arrange
        const uint8_t value = GENERATE(0x00, 0xFF);
        const uint16_t instruction = 0x6000 | (registerIndex << 8) | value;
        CAPTURE(value);

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        REQUIRE(interpreter.vxRegister(reg) == value);
        REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
    }

    SECTION("0x7*** instructions add the value chosen to the register") {
        // Arrange
        const uint8_t increment = GENERATE(0x10, 0x20);
        const uint16_t instruction = 0x7000 | (registerIndex << 8) | increment;
        const uint8_t expectedValue = initialValue + increment;
        CAPTURE(increment);

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        REQUIRE(interpreter.vxRegister(reg) == expectedValue);
        REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
    }
}
