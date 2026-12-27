module;
#include <cstdint>
export module Interpreter:InstructionDecoding;
import :Registers;

namespace chip8 {
    enum class InstructionNibblePart {
        Bits0To3 = 0,
        Bits4to7 = 4,
        Bits8To11 = 8,
        Bits12To15 = 12
    };

    enum class InstructionBytePart {
        Bits0To7 = 0,
        Bits8To15 = 8,
    };

    enum class InstructionCategory {
        Miscellaneous = 0x0,
        AbsoluteJump = 0x1,
        StartSubroutine = 0x2,
        SkipIfEqualToValue = 0x3,
        SkipIfNotEqualToValue = 0x4,
        SkipIfEqualToRegister = 0x5,
        StoreInVxRegister = 0x6,
        AddToVxRegister = 0x7,
        BinaryOperation = 0x8,
        SkipIfNotEqualToRegister = 0x9,
        StoreInIRegister = 0xA,
        IndexedJump = 0xB,
        GenerateRandomNumber = 0xC,
        DrawSprite = 0xD,
        Keys = 0xE,
        InputOutput = 0xF
    };

    [[nodiscard]] uint8_t getNibble(uint16_t instruction, InstructionNibblePart part) noexcept;
    [[nodiscard]] uint8_t getByte(uint16_t instruction, InstructionBytePart part) noexcept;
    [[nodiscard]] VxRegister getRegister(uint16_t instruction, InstructionNibblePart part) noexcept;
    [[nodiscard]] InstructionCategory getInstructionCategory(uint16_t instruction) noexcept;
    [[nodiscard]] uint16_t getAddress(uint16_t instruction) noexcept;
}
