#include "catch2/generators/catch_generators.hpp"
#include "catch2/catch_test_macros.hpp"

import Interpreter;

using namespace chip8;

TEST_CASE("0x3*** instructions skip if Vx equals the specified value") {
    Interpreter interpreter;
    const uint8_t matchedValue = GENERATE(0x00, 0xFF);
    const uint8_t registerIndex = GENERATE(0x0, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const uint16_t instruction = 0x3000 | registerIndex << 8 | matchedValue;
    const uint8_t registerValue = GENERATE(0x00, 0xFF);
    const auto expectedAdditionalEffect = matchedValue == registerValue
                                              ? AdditionalInstructionEffect::SkipNextInstruction
                                              : AdditionalInstructionEffect::None;
    CAPTURE(matchedValue);
    interpreter.vxRegister(reg) = registerValue;

    auto additionalEffect = interpreter.execute(instruction);

    REQUIRE(additionalEffect == expectedAdditionalEffect);
}

TEST_CASE("0x4*** instructions skip if Vx is different from the specified value") {
    Interpreter interpreter;
    const uint8_t matchedValue = GENERATE(0x00, 0xFF);
    const uint8_t registerIndex = GENERATE(0x0, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const uint16_t instruction = 0x4000 | registerIndex << 8 | matchedValue;
    const uint8_t registerValue = GENERATE(0x00, 0xFF);
    const auto expectedAdditionalEffect = matchedValue == registerValue
                                              ? AdditionalInstructionEffect::None
                                              : AdditionalInstructionEffect::SkipNextInstruction;
    CAPTURE(matchedValue);
    interpreter.vxRegister(reg) = registerValue;

    auto additionalEffect = interpreter.execute(instruction);

    REQUIRE(additionalEffect == expectedAdditionalEffect);
}

TEST_CASE("Skipping Instructions advance the program cointer by 4 when matching") {
    Interpreter interpreter;
    const uint8_t registerValue = GENERATE(0x00, 0xFF);
    const uint8_t instructionType = GENERATE(0x30, 0x40);
    const uint16_t expectedPCOffset = registerValue == 0x00 ^ instructionType == 0x40 ? 4 : 2;
    CAPTURE(registerValue);
    interpreter.vxRegister(VxRegister::V0) = registerValue;
    interpreter.memoryCell(Interpreter::RomStart) = instructionType;
    interpreter.memoryCell(Interpreter::RomStart + 1) = 0x00;

    interpreter.fetchAndExecute();

    REQUIRE(interpreter.programCounter() == Interpreter::RomStart + expectedPCOffset);
}
