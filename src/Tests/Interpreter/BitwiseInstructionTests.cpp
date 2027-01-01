#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("Bitwise instruction tests") {
    const auto register1Index = GENERATE(0, 15);
    const auto register2Index = GENERATE(1, 2);
    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const uint8_t value1 = GENERATE(0x00, 0xFF);
    const uint8_t value2 = GENERATE(0x00, 0xFF);
    CAPTURE(register1Index, register2Index, value1, value2);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(register1) = value1;
    interpreter.vxRegister(register2) = value2;

    SECTION("0x8**1 instructions calculate the bitwise-or result of two registers") {
        // Arrange
        const uint16_t instruction = 0x8001 | (register1Index << 8) | (register2Index << 4);

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        const uint8_t expectedValue = value1 | value2;
        REQUIRE(interpreter.vxRegister(register1) == expectedValue);
        REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
    }

    SECTION("0x8**2 instructions calculate the bitwise-and result of two registers") {
        // Arrange
        const uint16_t instruction = 0x8002 | (register1Index << 8) | (register2Index << 4);

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        const uint8_t expectedValue = value1 & value2;
        REQUIRE(interpreter.vxRegister(register1) == expectedValue);
        REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
    }

    SECTION("0x8**3 instructions calculate the bitwise-xor result of two registers") {
        // Arrange
        const uint16_t instruction = 0x8003 | (register1Index << 8) | (register2Index << 4);

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        const uint8_t expectedValue = value1 ^ value2;
        REQUIRE(interpreter.vxRegister(register1) == expectedValue);
        REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
    }
}
