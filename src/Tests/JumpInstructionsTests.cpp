#include "catch2/generators/catch_generators.hpp"
#include "catch2/catch_test_macros.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("0x1*** instructions jump to address") {
    // Arrange
    const uint16_t startingAddress = GENERATE(0x200, 0x300);
    const uint16_t targetAddress = GENERATE(0x300, 0x400);
    const uint16_t instruction = 0x1000 | targetAddress;
    CAPTURE(startingAddress, targetAddress);

    Interpreter interpreter { createInterpreter() };
    interpreter.programCounter() = startingAddress;

    // Act
    auto additionalEffect = interpreter.execute(instruction);

    // Assert
    REQUIRE(interpreter.programCounter() == targetAddress);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
}

TEST_CASE("0xB*** instructions jump to address + V0") {
    // Arrange
    const uint16_t startingAddress = GENERATE(0x200, 0x300);
    const uint16_t targetAddress = GENERATE(0x300, 0x400, 0xF00);
    const uint16_t instruction = 0xB000 | targetAddress;
    const uint8_t offset = GENERATE(0x0, 0x0F, 0xFF);
    CAPTURE(startingAddress, targetAddress, offset);

    Interpreter interpreter { createInterpreter() };
    interpreter.programCounter() = startingAddress;
    interpreter.vxRegister(VxRegister::V0) = offset;

    // Act
    auto additionalEffect = interpreter.execute(instruction);

    // Assert
    const uint16_t expectedAddress = targetAddress + offset;
    REQUIRE(interpreter.programCounter() == expectedAddress);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
}

TEST_CASE("0xB*** instructions don't jump to out of bound memory") {
    // Arrange
    constexpr uint16_t instruction = 0xB000 | 0xFF;

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(VxRegister::V0) = 0xFF;

    // Act
    interpreter.execute(instruction);

    // Assert
    REQUIRE(interpreter.programCounter() <= 0xFFF);
}

TEST_CASE("Fetching and executing jump instructions don't increment the program counter") {
    // Arrange
    const uint16_t instruction = GENERATE(0x1300, 0xB300);
    CAPTURE(instruction);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(VxRegister::V0) = 0x0;
    interpreter.memoryCell(MemoryMap::RomStart) = instruction >> 8;
    interpreter.memoryCell(MemoryMap::RomStart + 1) = instruction & 0xFF;

    // Act
    interpreter.fetchAndExecute();

    // Assert
    REQUIRE(interpreter.programCounter() == 0x300);
}
