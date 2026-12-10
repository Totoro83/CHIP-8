module;
#include <algorithm>
#include <cstdint>
#include <ranges>
module Interpreter;
import :BinaryInstructionExecutor;
import :InputOutputInstructionExecutor;

namespace chip8 {
    namespace {
        enum class InstructionNibblePart {
            Bits0To3 = 0,
            Bits4to7 = 4,
            Bits8To11 = 8,
            Bits12To15 = 12
        };

        enum class InstructionBytePart {
            Bits0To7 = 0,
            //Bits8To15 = 8,
        };

        enum class InstructionCategory {
            StoreInVxRegister = 0x6,
            AddToVxRegister = 0x7,
            BinaryOperation = 0x8,
            StoreInIRegister = 0xA,
            InputOutput = 0xF
        };

        uint8_t getNibble(const uint16_t instruction, InstructionNibblePart part) noexcept {
            return (instruction >> static_cast<uint8_t>(part)) & 0xF;
        }

        uint8_t getByte(const uint16_t instruction, InstructionBytePart part) noexcept {
            return (instruction >> static_cast<uint8_t>(part)) & 0xFF;
        }

        VxRegister getRegister(const uint16_t instruction, const InstructionNibblePart part) noexcept {
            return static_cast<VxRegister>(getNibble(instruction, part));
        }

        InstructionCategory GetInstructionCategory(const uint16_t instruction) noexcept {
            return static_cast<InstructionCategory>(getNibble(instruction, InstructionNibblePart::Bits12To15));
        }
    }

    void InstructionExecutor::execute(const uint16_t instruction) const noexcept {
        switch (GetInstructionCategory(instruction)) {
            case InstructionCategory::StoreInVxRegister: {
                const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                m_registers.vx(reg) = instruction & 0xFF;
                break;
            }
            case InstructionCategory::AddToVxRegister: {
                const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                m_registers.vx(reg) += instruction & 0xFF;
                break;
            }
            case InstructionCategory::BinaryOperation: {
                const auto reg1 { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                const auto reg2 { getRegister(instruction, InstructionNibblePart::Bits4to7) };
                const auto operation = static_cast<BinaryOperation>(
                    getNibble(instruction, InstructionNibblePart::Bits0To3));
                const BinaryInstructionExecutor executor { m_registers };
                executor.execute(operation, reg1, reg2);
                break;
            }
            case InstructionCategory::StoreInIRegister: {
                const auto address { instruction & 0xFFF };
                m_registers.i() = address;
                break;
            }
            case InstructionCategory::InputOutput: {
                const auto type { getByte(instruction, InstructionBytePart::Bits0To7) };
                const auto reg { static_cast<VxRegister>(getNibble(instruction, InstructionNibblePart::Bits8To11)) };
                InputOutputInstructionExecutor executor { m_registers, m_memory };
                executor.execute(static_cast<InputOutputOperation>(type), reg);
                break;
            }
        }
    }
}
