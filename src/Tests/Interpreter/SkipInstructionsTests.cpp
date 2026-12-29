#include "catch2/generators/catch_generators.hpp"
#include "catch2/catch_test_macros.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("Skip instructions comparing to constants tests") {
    const uint8_t matchedValue = GENERATE(0x00, 0xFF);
    const uint8_t registerIndex = GENERATE(0x0, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const uint8_t registerValue = GENERATE(0x00, 0xFF);
    CAPTURE(matchedValue, registerIndex, registerValue);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(reg) = registerValue;

    SECTION("0x3*** instructions skip if Vx equals the specified value") {
        // Arrange
        const uint16_t instruction = 0x3000 | registerIndex << 8 | matchedValue;
        const auto expectedAdditionalEffect = matchedValue == registerValue
                                                  ? AdditionalInstructionEffect::SkipNextInstruction
                                                  : AdditionalInstructionEffect::None;

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        CHECK(additionalEffect == expectedAdditionalEffect);
    }

    SECTION("0x4*** instructions skip if Vx is different from the specified value") {
        // Arrange
        const uint16_t instruction = 0x4000 | registerIndex << 8 | matchedValue;
        const auto expectedAdditionalEffect = matchedValue == registerValue
                                                  ? AdditionalInstructionEffect::None
                                                  : AdditionalInstructionEffect::SkipNextInstruction;

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        CHECK(additionalEffect == expectedAdditionalEffect);
    }
}

TEST_CASE("Register comparison tests") {
    const uint8_t value1 = GENERATE(0x00, 0xFF);
    const uint8_t value2 = GENERATE(0x00, 0xFF);
    const uint8_t registerIndex1 = GENERATE(0x0, 0xF);
    const uint8_t registerIndex2 = GENERATE(0x1, 0xE);
    CAPTURE(value1, value2, registerIndex1, registerIndex2);

    const auto register1 = static_cast<VxRegister>(registerIndex1);
    const auto register2 = static_cast<VxRegister>(registerIndex2);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(register1) = value1;
    interpreter.vxRegister(register2) = value2;

    SECTION("0x5*** instructions skip if two registers are equal") {
        // Arrange
        const uint16_t instruction = 0x5000 | registerIndex1 << 8 | registerIndex2 << 4;
        const auto expectedAdditionalEffect = value1 == value2
                                                  ? AdditionalInstructionEffect::SkipNextInstruction
                                                  : AdditionalInstructionEffect::None;

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        CHECK(additionalEffect == expectedAdditionalEffect);
    }

    SECTION("0x9*** instructions skip if two registers are not equal") {
        // Arrange
        const uint16_t instruction = 0x9000 | registerIndex1 << 8 | registerIndex2 << 4;
        const auto expectedAdditionalEffect = value1 == value2
                                                  ? AdditionalInstructionEffect::None
                                                  : AdditionalInstructionEffect::SkipNextInstruction;

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        CHECK(additionalEffect == expectedAdditionalEffect);
    }
}

TEST_CASE("Skipping Instructions advance the program cointer by 4 when matching") {
    // Arrange
    const uint8_t registerValue = GENERATE(0x00, 0xFF);
    const uint8_t instructionType = GENERATE(0x30, 0x40);
    const uint16_t expectedPCOffset = registerValue == 0x00 ^ instructionType == 0x40 ? 4 : 2;
    CAPTURE(registerValue, instructionType);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(VxRegister::V0) = registerValue;
    interpreter.memoryCell(MemoryMap::RomStart) = instructionType;
    interpreter.memoryCell(MemoryMap::RomStart + 1) = 0x00;

    // Act
    interpreter.fetchAndExecute();

    // Assert
    CHECK(interpreter.programCounter() == MemoryMap::RomStart + expectedPCOffset);
}
