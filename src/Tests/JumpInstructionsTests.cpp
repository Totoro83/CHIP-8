#include "catch2/generators/catch_generators.hpp"
#include "catch2/catch_test_macros.hpp"

import Interpreter;

using namespace chip8;

TEST_CASE("0x1*** instructions jump to address") {
    Interpreter interpreter;
    const uint16_t startingAddress = GENERATE(0x200, 0x300);
    const uint16_t targetAddress = GENERATE(0x300, 0x400);
    const uint16_t instruction = 0x1000 | targetAddress;
    CAPTURE(startingAddress, targetAddress);
    interpreter.programCounter() = startingAddress;

    auto additionalEffect = interpreter.execute(instruction);

    REQUIRE(interpreter.programCounter() == targetAddress);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
}

TEST_CASE("0xB*** instructions jump to address + V0") {
    Interpreter interpreter;
    const uint16_t startingAddress = GENERATE(0x200, 0x300);
    const uint16_t targetAddress = GENERATE(0x300, 0x400, 0xF00);
    const uint16_t instruction = 0xB000 | targetAddress;
    const uint8_t offset = GENERATE(0x0, 0x0F, 0xFF);
    const uint16_t expectedAddress = targetAddress + offset;
    CAPTURE(startingAddress, targetAddress, offset);
    interpreter.programCounter() = startingAddress;
    interpreter.vxRegister(VxRegister::V0) = offset;

    auto additionalEffect = interpreter.execute(instruction);

    REQUIRE(interpreter.programCounter() == expectedAddress);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
}

TEST_CASE("0xB*** instructions don't jump to out of bound memory") {
    Interpreter interpreter;
    constexpr uint16_t instruction = 0xB000 | 0xFF;
    interpreter.vxRegister(VxRegister::V0) = 0xFF;

    interpreter.execute(instruction);

    REQUIRE(interpreter.programCounter() <= 0xFFF);
}

TEST_CASE("Fetching and executing jump instructions don't increment the program counter") {
    Interpreter interpreter;
    const uint16_t instruction = GENERATE(0x1300, 0xB300);
    CAPTURE(instruction);
    interpreter.vxRegister(VxRegister::V0) = 0x0;
    interpreter.memoryCell(Interpreter<>::RomStart) = instruction >> 8;
    interpreter.memoryCell(Interpreter<>::RomStart + 1) = instruction & 0xFF;

    interpreter.fetchAndExecute();

    REQUIRE(interpreter.programCounter() == 0x300);
}
