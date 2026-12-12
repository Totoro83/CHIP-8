#include "catch2/generators/catch_generators.hpp"
#include "catch2/catch_test_macros.hpp"

import Interpreter;

using namespace chip8;

TEST_CASE("Skip instruction tests") {
    Interpreter interpreter;
    const uint8_t matchedValue = GENERATE(0x00, 0xFF);
    const uint8_t registerIndex = GENERATE(0x0, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const uint8_t registerValue = GENERATE(0x00, 0xFF);
    CAPTURE(matchedValue, registerIndex, registerValue);
    interpreter.vxRegister(reg) = registerValue;

    SECTION("0x3*** instructions skip if Vx equals the specified value") {
        const uint16_t instruction = 0x3000 | registerIndex << 8 | matchedValue;
        const auto expectedAdditionalEffect = matchedValue == registerValue
                                                  ? AdditionalInstructionEffect::SkipNextInstruction
                                                  : AdditionalInstructionEffect::None;

        auto additionalEffect = interpreter.execute(instruction);

        REQUIRE(additionalEffect == expectedAdditionalEffect);
    }

    SECTION("0x4*** instructions skip if Vx is different from the specified value") {
        const uint16_t instruction = 0x4000 | registerIndex << 8 | matchedValue;
        const auto expectedAdditionalEffect = matchedValue == registerValue
                                                  ? AdditionalInstructionEffect::None
                                                  : AdditionalInstructionEffect::SkipNextInstruction;

        auto additionalEffect = interpreter.execute(instruction);

        REQUIRE(additionalEffect == expectedAdditionalEffect);
    }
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
