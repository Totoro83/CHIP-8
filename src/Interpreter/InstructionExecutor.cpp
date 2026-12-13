module;
#include <cstdint>
module Interpreter;
import :InstructionDecoding;
import :BinaryInstructionExecutor;
import :InputOutputInstructionExecutor;
import :MiscellaneousInstructionExecutor;

namespace chip8 {
    AdditionalInstructionEffect InstructionExecutor::operator()(const uint16_t instruction) const noexcept {
        switch (getInstructionCategory(instruction)) {
            case InstructionCategory::Miscellaneous: {
                const auto operation = static_cast<MiscellaneousOperation>(
                    getByte(instruction, InstructionBytePart::Bits0To7));
                const MiscellaneousInstructionExecutor executor { m_registers, m_stack };
                return executor(operation);
            }
            case InstructionCategory::AbsoluteJump: {
                const auto address = getAddress(instruction);
                m_registers.programCounter() = address;
                return AdditionalInstructionEffect::DontIncrementProgramCounter;
            }
            case InstructionCategory::StartSubroutine: {
                const auto address = getAddress(instruction);
                m_stack.push(m_registers.programCounter());
                m_registers.programCounter() = address;
                return AdditionalInstructionEffect::DontIncrementProgramCounter;
            }
            case InstructionCategory::SkipIfEqualToValue: {
                const auto value = getByte(instruction, InstructionBytePart::Bits0To7);
                const auto reg = getRegister(instruction, InstructionNibblePart::Bits8To11);
                if (m_registers.vx(reg) == value)
                    return AdditionalInstructionEffect::SkipNextInstruction;
                break;
            }
            case InstructionCategory::SkipIfNotEqualToValue: {
                const auto value = getByte(instruction, InstructionBytePart::Bits0To7);
                const auto reg = getRegister(instruction, InstructionNibblePart::Bits8To11);
                if (m_registers.vx(reg) != value)
                    return AdditionalInstructionEffect::SkipNextInstruction;
                break;
            }
            case InstructionCategory::SkipIfEqualToRegister: {
                const auto register1 = getRegister(instruction, InstructionNibblePart::Bits8To11);
                const auto register2 = getRegister(instruction, InstructionNibblePart::Bits4to7);
                unsigned char val1 = m_registers.vx(register1);
                unsigned char val2 = m_registers.vx(register2);
                if (val1 == val2)
                    return AdditionalInstructionEffect::SkipNextInstruction;
                break;
            }
            case InstructionCategory::StoreInVxRegister: {
                const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                const auto value { getByte(instruction, InstructionBytePart::Bits0To7) };
                m_registers.vx(reg) = value;
                break;
            }
            case InstructionCategory::AddToVxRegister: {
                const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                const auto value { getByte(instruction, InstructionBytePart::Bits0To7) };
                m_registers.vx(reg) += value;
                break;
            }
            case InstructionCategory::BinaryOperation: {
                const auto reg1 { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                const auto reg2 { getRegister(instruction, InstructionNibblePart::Bits4to7) };
                const auto operation = static_cast<BinaryOperation>(
                    getNibble(instruction, InstructionNibblePart::Bits0To3));
                const BinaryInstructionExecutor executor { m_registers };
                executor(operation, reg1, reg2);
                break;
            }
            case InstructionCategory::StoreInIRegister: {
                const auto address { getAddress(instruction) };
                m_registers.i() = address;
                break;
            }
            case InstructionCategory::IndexedJump: {
                const auto address = getAddress(instruction);
                m_registers.programCounter() = (address + m_registers.vx(VxRegister::V0)) % (m_memory.size());
                return AdditionalInstructionEffect::DontIncrementProgramCounter;
            }
            case InstructionCategory::InputOutput: {
                const auto type { getByte(instruction, InstructionBytePart::Bits0To7) };
                const auto reg { static_cast<VxRegister>(getNibble(instruction, InstructionNibblePart::Bits8To11)) };
                const InputOutputInstructionExecutor executor { m_registers, m_memory };
                executor(static_cast<InputOutputOperation>(type), reg);
                break;
            }
        }
        return AdditionalInstructionEffect::None;
    }
}
