module;
#include <cstdint>
module Interpreter;
import :InstructionDecoding;
import :Registers;

namespace chip8 {
    std::uint8_t getNibble(const uint16_t instruction, InstructionNibblePart part) noexcept {
        return (instruction >> static_cast<uint8_t>(part)) & 0xF;
    }

    uint8_t getByte(const uint16_t instruction, InstructionBytePart part) noexcept {
        return (instruction >> static_cast<uint8_t>(part)) & 0xFF;
    }

    VxRegister getRegister(const uint16_t instruction, const InstructionNibblePart part) noexcept {
        return static_cast<VxRegister>(getNibble(instruction, part));
    }

    InstructionCategory getInstructionCategory(const uint16_t instruction) noexcept {
        return static_cast<InstructionCategory>(getNibble(instruction, InstructionNibblePart::Bits12To15));
    }

    uint16_t getAddress(const uint16_t instruction) noexcept {
        return instruction & 0xFFF;
    }
}
