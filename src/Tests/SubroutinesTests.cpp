#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;

using namespace chip8;

TEST_CASE("Initially the stack is empty") {
    Interpreter interpreter;

    REQUIRE(interpreter.stack().size() == 0);
}

TEST_CASE("0x2*** instructions start a coroutine") {
    Interpreter interpreter;
    uint8_t startingAddress = GENERATE(0x200, 0x500);
    uint16_t targetAddress = GENERATE(0x300, 0x400);
    uint16_t instruction = 0x2000 | targetAddress;
    CAPTURE(startingAddress, targetAddress);
    interpreter.programCounter() = startingAddress;

    auto additionalEffect = interpreter.execute(instruction);

    REQUIRE(interpreter.programCounter() == targetAddress);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
    REQUIRE(interpreter.stack().size() == 1);
    REQUIRE(interpreter.stack().top() == startingAddress);
}

TEST_CASE("0x00EE instruction stops a coroutine") {
    Interpreter interpreter;
    const uint16_t startingAddress = GENERATE(0x200, 0x500);
    const uint16_t startRoutineInstruction = 0x2000 | startingAddress;
    CAPTURE(startingAddress);
    interpreter.programCounter() = startingAddress;
    interpreter.execute(startRoutineInstruction);

    auto additionalEffect = interpreter.execute(0x00EE);

    REQUIRE(interpreter.programCounter() == startingAddress);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
    REQUIRE(interpreter.stack().size() == 0);
}

TEST_CASE("Executing 0x00EE instructions with empty stack ignores the instruction") {
    Interpreter interpreter;

    auto additionalEffect = interpreter.execute(0x00EE);

    REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("Subroutines can be nested") {
    Interpreter interpreter;

    interpreter.execute(0x2300);
    interpreter.execute(0x2400);
    interpreter.execute(0x2500);
    interpreter.execute(0x00EE);
    interpreter.execute(0x00EE);

    REQUIRE(interpreter.programCounter() == 0x300);
    REQUIRE(interpreter.stack().size() == 1);
}
