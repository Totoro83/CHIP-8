#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("Initially the stack is empty") {
    // Arrange
    Interpreter interpreter { createInterpreter() };

    // Assert
    REQUIRE(interpreter.stack().empty());
}

TEST_CASE("0x2*** instructions start a coroutine") {
    // Arrange
    uint8_t startingAddress = GENERATE(0x200, 0x500);
    uint16_t targetAddress = GENERATE(0x300, 0x400);
    uint16_t instruction = 0x2000 | targetAddress;
    CAPTURE(startingAddress, targetAddress);

    Interpreter interpreter { createInterpreter() };
    interpreter.programCounter() = startingAddress;

    // Act
    auto additionalEffect = interpreter.execute(instruction);

    // Assert
    REQUIRE(interpreter.programCounter() == targetAddress);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
    REQUIRE(interpreter.stack().size() == 1);
    REQUIRE(interpreter.stack().top() == startingAddress);
}

TEST_CASE("0x00EE instruction stops a coroutine") {
    // Arrange
    const uint16_t startingAddress = GENERATE(0x200, 0x500);
    const uint16_t startRoutineInstruction = 0x2000 | startingAddress;
    CAPTURE(startingAddress);

    Interpreter interpreter { createInterpreter() };
    interpreter.programCounter() = startingAddress;
    interpreter.execute(startRoutineInstruction);

    // Act
    auto additionalEffect = interpreter.execute(0x00EE);

    // Assert
    REQUIRE(interpreter.programCounter() == startingAddress + 2);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
    REQUIRE(interpreter.stack().size() == 0);
}

TEST_CASE("Executing 0x00EE instructions with empty stack ignores the instruction") {
    // Arrange
    Interpreter interpreter { createInterpreter() };

    // Act
    auto additionalEffect = interpreter.execute(0x00EE);

    // Assert
    REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("Subroutines can be nested") {
    // Arrange
    Interpreter interpreter { createInterpreter() };

    // Act
    interpreter.execute(0x2300); // Execute subroutine at address 0x300
    interpreter.execute(0x2400); // Execute subroutine at address 0x400
    interpreter.execute(0x2500); // Execute subroutine at address 0x500
    interpreter.execute(0x00EE); // Return from the subroutine
    interpreter.execute(0x00EE); // Return from the subroutine

    // Assert
    REQUIRE(interpreter.programCounter() == 0x302);
    REQUIRE(interpreter.stack().size() == 1);
}
