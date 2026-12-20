#include <ranges>
#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;

using namespace chip8;

TEST_CASE("The first executed instruction is the first instruction in a rom") {
    Interpreter interpreter;

    REQUIRE(interpreter.programCounter() == Interpreter<>::RomStart);
    REQUIRE(Interpreter<>::RomStart == 0x200);
}

TEST_CASE("Instructions are correctly fetched and executed") {
    Interpreter interpreter;
    const uint8_t target = GENERATE(0x0F, 0xFF);
    const uint16_t address = GENERATE(0x200, 0x400);
    const uint8_t registerIndex = GENERATE(0x0, 0xF);
    const auto reg { static_cast<VxRegister>(registerIndex) };
    interpreter.vxRegister(reg) = 0x10;
    const uint8_t instructionType = GENERATE(0x60, 0x70);
    const uint16_t instruction = instructionType << 8 | registerIndex << 8 | target;
    const uint8_t expectedValue = instructionType == 0x60 ? target : target + 0x10;
    CAPTURE(target, address, registerIndex, instructionType);
    interpreter.programCounter() = address;
    interpreter.memoryCell(address) = instruction >> 8;
    interpreter.memoryCell(address + 1) = instruction & 0xFF;

    interpreter.fetchAndExecute();

    REQUIRE(interpreter.vxRegister(reg) == expectedValue);
    REQUIRE(interpreter.programCounter() == address + 2);
}

TEST_CASE("Fetch and execute keeps the program counter in bounds") {
    Interpreter interpreter;
    const uint16_t instruction = GENERATE(0x6000, 0x3000);
    interpreter.programCounter() = 0xFFE;
    interpreter.memoryCell(interpreter.programCounter()) = instruction >> 8;
    interpreter.memoryCell(interpreter.programCounter() + 1) = instruction & 0xFF;
    CAPTURE(instruction);
    interpreter.vxRegister(VxRegister::V0) = 0;

    interpreter.fetchAndExecute();

    REQUIRE(interpreter.programCounter() <= 0xFFF);
}
