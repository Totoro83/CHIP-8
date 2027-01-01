module;
#include <cstdint>
export module Interpreter:InstructionDecoding;
import :Registers;
import :InstructionExecutor;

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

    [[nodiscard]] uint8_t getNibble(uint16_t instruction, InstructionNibblePart part) noexcept;
    [[nodiscard]] uint8_t getByte(uint16_t instruction, InstructionBytePart part) noexcept;
    [[nodiscard]] VxRegister getRegister(uint16_t instruction, InstructionNibblePart part) noexcept;
    [[nodiscard]] InstructionCategory getInstructionCategory(uint16_t instruction) noexcept;
    [[nodiscard]] uint16_t getAddress(uint16_t instruction) noexcept;
}
