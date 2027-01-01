#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("0x8**0 instructions assign the value of one register to another") {
    // Arrange
    const auto register1Index = GENERATE(0, 15);
    const auto register2Index = GENERATE(1, 2);
    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const uint8_t initialValue = GENERATE(0x00, 0x10);
    const uint8_t targetValue = GENERATE(0x00, 0x20);
    CAPTURE(register1Index, register2Index, initialValue, targetValue);

    Interpreter interpreter { createInterpreter() };
    const uint16_t instruction = 0x8000 | (register1Index << 8) | (register2Index << 4);
    interpreter.vxRegister(register1) = initialValue;
    interpreter.vxRegister(register2) = targetValue;

    // Act
    auto additionalEffect = interpreter.execute(instruction);

    // Assert
    REQUIRE(interpreter.vxRegister(register1) == targetValue);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
}
