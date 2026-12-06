module Emulator;

import :CPU;

namespace {
    enum class InstructionPart {
        Bits0To3 = 0,
        Bits4to7 = 4,
        Bits8To11 = 8,
        Bits12To15 = 12
    };

    int getNibble(uint16_t instruction, InstructionPart part) {
        return (instruction >> static_cast<uint8_t>(part)) & 0xF;
    }

    VxRegister getRegister(const uint16_t instruction, const InstructionPart part) {
        return static_cast<VxRegister>(getNibble(instruction, part));
    }
}

void CPU::execute(const uint16_t instruction) noexcept {
    switch (getNibble(instruction, InstructionPart::Bits12To15)) {
        case 0x6: {
            const auto reg { getRegister(instruction, InstructionPart::Bits8To11) };
            vxRegister(reg) = instruction & 0xFF;
            break;
        }
        case 0x7: {
            const auto reg { getRegister(instruction, InstructionPart::Bits8To11) };
            vxRegister(reg) += instruction & 0xFF;
            break;
        }
        case 0x8: {
            const auto reg1 { getRegister(instruction, InstructionPart::Bits8To11) };
            const auto reg2 { getRegister(instruction, InstructionPart::Bits4to7) };
            const auto operation = static_cast<BinaryOperation>(getNibble(instruction, InstructionPart::Bits0To3));
            executeBinaryOperation(operation, reg1, reg2);
            break;
        }
    }
}

void CPU::executeBinaryOperation(const BinaryOperation operation,
                                 const VxRegister register1,
                                 const VxRegister register2) {
    switch (operation) {
        case BinaryOperation::Or:
            vxRegister(register1) |= vxRegister(register2);
            break;
        case BinaryOperation::And:
            vxRegister(register1) &= vxRegister(register2);
            break;
        case BinaryOperation::Xor:
            vxRegister(register1) ^= vxRegister(register2);
            break;
        case BinaryOperation::Add: {
            const auto value1 = vxRegister(register1);
            const auto value2 = vxRegister(register2);
            vxRegister(register1) += vxRegister(register2);
            vxRegister(VxRegister::VF) = value1 + value2 > 0xFF ? 1 : 0;
            break;
        }
        case BinaryOperation::Subtract: {
            const auto value1 = vxRegister(register1);
            const auto value2 = vxRegister(register2);
            vxRegister(register1) -= value2;
            vxRegister(VxRegister::VF) = value1 < value2 ? 1 : 0;
            break;
        }
        case BinaryOperation::ShiftRight: {
            const auto value2 = vxRegister(register2);
            vxRegister(register1) = value2 >> 1;
            vxRegister(VxRegister::VF) = value2 & 0x01;
            break;
        }
        case BinaryOperation::ShiftLeft: {
            const auto value2 = vxRegister(register2);
            vxRegister(register1) = value2 << 1;
            vxRegister(VxRegister::VF) = value2 & 0x80 ? 1 : 0;
            break;
        }
        case BinaryOperation::SubtractInverted: {
            const auto value1 = vxRegister(register1);
            const auto value2 = vxRegister(register2);
            vxRegister(register1) = value2 - value1;
            vxRegister(VxRegister::VF) = value2 < value1 ? 1 : 0;
            break;
        }
    }
}
