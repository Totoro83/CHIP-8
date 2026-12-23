#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/generators/catch_generators_range.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("Registers Vx can be independently read and written") {
    // Arrange
    const uint8_t value1 = GENERATE(1, 2);
    const uint8_t value2 = 2 - value1;
    const auto registerIndex1 = GENERATE(range(0, 15));
    const auto registerIndex2 = GENERATE_COPY(range(registerIndex1 + 1, 16));
    const auto register1 { static_cast<VxRegister>(registerIndex1) };
    const auto register2 { static_cast<VxRegister>(registerIndex2) };
    CAPTURE(value1, registerIndex1, registerIndex2);

    Interpreter interpreter { createInterpreter() };

    // Act
    interpreter.vxRegister(register1) = value1;
    interpreter.vxRegister(register2) = value2;

    // Assert
    REQUIRE(interpreter.vxRegister(register1) == value1);
    REQUIRE(interpreter.vxRegister(register2) == value2);
    REQUIRE(static_cast<const Interpreter>(interpreter).vxRegister(register1) == value1);
    REQUIRE(static_cast<const Interpreter>(interpreter).vxRegister(register2) == value2);
}

TEST_CASE("Register I can contain 12 bits wide values") {
    // Arrange
    Interpreter interpreter { createInterpreter() };
    const uint16_t value = GENERATE(0, 0xFFF);
    CAPTURE(value);

    // Act
    interpreter.iRegister() = value;

    // Assert
    REQUIRE(interpreter.iRegister() == value);
    REQUIRE(static_cast<const Interpreter>(interpreter).iRegister() == value);
}
