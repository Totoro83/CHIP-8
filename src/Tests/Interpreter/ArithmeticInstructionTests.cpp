#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("Arithmetic instruction tests") {
    const auto register1Index = GENERATE(0, 14, 15);
    const auto register2Index = GENERATE(1, 2);
    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const uint8_t value1 = GENERATE(0x00, 0x10, 0xFF);
    const uint8_t value2 = GENERATE(0x00, 0x10, 0xFF);
    CAPTURE(register1Index, register2Index, value1, value2);

    SECTION("No quirk enabled tests") {
        Interpreter interpreter { createInterpreter() };
        interpreter.vxRegister(register1) = value1;
        interpreter.vxRegister(register2) = value2;

        SECTION("0x8**4 instructions calculate the sum of two registers with carry") {
            // Arrange
            const uint16_t instruction = 0x8004 | (register1Index << 8) | (register2Index << 4);

            // Act
            auto additionalEffect = interpreter.execute(instruction);

            // Assert
            const uint8_t expectedValue = value1 + value2;
            const uint8_t expectedCarry = value1 + value2 > 0xFF ? 1 : 0;
            if (register1 != VxRegister::VF) {
                CHECK(interpreter.vxRegister(register1) == expectedValue);
            }
            CHECK(interpreter.vxRegister(VxRegister::VF) == expectedCarry);
            CHECK(additionalEffect == AdditionalInstructionEffect::None);
        }

        SECTION("0x8**5 instructions calculate the difference between two registers with borrow") {
            // Arrange
            const uint16_t instruction = 0x8005 | (register1Index << 8) | (register2Index << 4);

            // Act
            auto additionalEffect = interpreter.execute(instruction);

            // Assert
            const uint8_t expectedValue = value1 - value2;
            const uint8_t expectedBorrowFlag = value1 < value2 ? 0 : 1;
            if (register1 != VxRegister::VF) {
                CHECK(interpreter.vxRegister(register1) == expectedValue);
            }
            CHECK(interpreter.vxRegister(VxRegister::VF) == expectedBorrowFlag);
            CHECK(additionalEffect == AdditionalInstructionEffect::None);
        }

        SECTION(
                "0x8**6 instructions without shiftQuirk right-shifts one register value while saving the discarded bit") {
            // Arrange
            const uint16_t instruction = 0x8006 | (register1Index << 8) | (register2Index << 4);

            // Act
            auto additionalEffect = interpreter.execute(instruction);

            // Assert
            const uint8_t expectedValue = value2 >> 1;
            const uint8_t discardedBit = value2 & 0x01;
            if (register1 != VxRegister::VF) {
                CHECK(interpreter.vxRegister(register1) == expectedValue);
            }
            CHECK(interpreter.vxRegister(register2) == value2);
            CHECK(interpreter.vxRegister(VxRegister::VF) == discardedBit);
            CHECK(additionalEffect == AdditionalInstructionEffect::None);
        }

        SECTION("0x8**7 instructions calculate the difference between two registers inverting the registers") {
            // Arrange
            const uint16_t instruction = 0x8007 | (register1Index << 8) | (register2Index << 4);

            // Act
            auto additionalEffect = interpreter.execute(instruction);

            // Assert
            const uint8_t expectedValue = value2 - value1;
            const uint8_t expectedBorrowFlag = value2 < value1 ? 0 : 1;
            if (register1 != VxRegister::VF) {
                CHECK(interpreter.vxRegister(register1) == expectedValue);
            }
            CHECK(interpreter.vxRegister(VxRegister::VF) == expectedBorrowFlag);
            CHECK(additionalEffect == AdditionalInstructionEffect::None);
        }

        SECTION("0x8**E instructions left-shifts one register value while saving the discarded bit") {
            // Arrange
            const uint16_t instruction = 0x800E | (register1Index << 8) | (register2Index << 4);

            // Act
            auto additionalEffect = interpreter.execute(instruction);

            // Assert
            const uint8_t expectedValue = value2 << 1;
            const uint8_t discardedBit = value2 & 0x80 ? 1 : 0;
            if (register1 != VxRegister::VF) {
                CHECK(interpreter.vxRegister(register1) == expectedValue);
            }
            CHECK(interpreter.vxRegister(register2) == value2);
            CHECK(interpreter.vxRegister(VxRegister::VF) == discardedBit);
            CHECK(additionalEffect == AdditionalInstructionEffect::None);
        }
    }

    SECTION("shiftQuirk tests") {
        auto quirks { Quirks::ShiftQuirk };

        Interpreter interpreter { createInterpreter(quirks) };
        interpreter.vxRegister(register1) = value1;
        interpreter.vxRegister(register2) = value2;

        SECTION("0x8**6 instructions with shiftQuirk right-shifts the same register it reads") {
            // Arrange
            const uint16_t instruction = 0x8006 | (register1Index << 8) | (register2Index << 4);

            // Act
            auto additionalEffect = interpreter.execute(instruction);

            // Assert
            const uint8_t expectedValue = value1 >> 1;
            const uint8_t discardedBit = value1 & 0x01;
            if (register1 != VxRegister::VF) {
                CHECK(interpreter.vxRegister(register1) == expectedValue);
            }
            CHECK(interpreter.vxRegister(VxRegister::VF) == discardedBit);
            CHECK(additionalEffect == AdditionalInstructionEffect::None);
        }

        SECTION("0x8**E instructions with shiftQuirk right-shifts the same register it reads") {
            // Arrange
            const uint16_t instruction = 0x800E | (register1Index << 8) | (register2Index << 4);

            // Act
            auto additionalEffect = interpreter.execute(instruction);

            // Assert
            const uint8_t expectedValue = value1 << 1;
            const uint8_t discardedBit = value1 & 0x80 ? 1 : 0;
            if (register1 != VxRegister::VF) {
                CHECK(interpreter.vxRegister(register1) == expectedValue);
            }
            CHECK(interpreter.vxRegister(VxRegister::VF) == discardedBit);
            CHECK(additionalEffect == AdditionalInstructionEffect::None);
        }
    }
}
