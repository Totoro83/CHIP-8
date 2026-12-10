module;
#include <algorithm>
#include <cstdint>
#include <ranges>
module Interpreter;
import :BinaryInstructionExecutor;
import :InputOutputInstructionExecutor;
import :InstructionDecoding;

namespace chip8 {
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
