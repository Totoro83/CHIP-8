module Interpreter;

namespace {
    enum class InstructionPart {
        Bits0To3 = 0,
        Bits4to7 = 4,
        Bits8To11 = 8,
        Bits12To15 = 12
    };

    enum class InstructionCategory {
        StoreInVxRegister = 0x6,
        AddToVxRegister = 0x7,
        BinaryOperation = 0x8,
        StoreInIRegister = 0xA,
        InputOutput = 0xF
    };

    int getNibble(const uint16_t instruction, InstructionPart part) noexcept {
        return (instruction >> static_cast<uint8_t>(part)) & 0xF;
    }

    VxRegister getRegister(const uint16_t instruction, const InstructionPart part) noexcept {
        return static_cast<VxRegister>(getNibble(instruction, part));
    }

    InstructionCategory GetInstructionCategory(const uint16_t instruction) noexcept {
        return static_cast<InstructionCategory>(getNibble(instruction, InstructionPart::Bits12To15));
    }
}

void Interpreter::execute(const uint16_t instruction) noexcept {
    switch (GetInstructionCategory(instruction)) {
        case InstructionCategory::StoreInVxRegister: {
            const auto reg { getRegister(instruction, InstructionPart::Bits8To11) };
            vxRegister(reg) = instruction & 0xFF;
            break;
        }
        case InstructionCategory::AddToVxRegister: {
            const auto reg { getRegister(instruction, InstructionPart::Bits8To11) };
            vxRegister(reg) += instruction & 0xFF;
            break;
        }
        case InstructionCategory::BinaryOperation: {
            const auto reg1 { getRegister(instruction, InstructionPart::Bits8To11) };
            const auto reg2 { getRegister(instruction, InstructionPart::Bits4to7) };
            const auto operation = static_cast<BinaryOperation>(getNibble(instruction, InstructionPart::Bits0To3));
            executeBinaryOperation(operation, reg1, reg2);
            break;
        }
        case InstructionCategory::StoreInIRegister: {
            const auto address { instruction & 0xFFF };
            iRegister() = address;
            break;
        }
        case InstructionCategory::InputOutput:
            const auto reg { getRegister(instruction, InstructionPart::Bits8To11) };
            iRegister() += vxRegister(reg);
            break;
    }
}

void Interpreter::executeBinaryOperation(const BinaryOperation operation,
                                         const VxRegister register1,
                                         const VxRegister register2) noexcept {
    const auto value1 = vxRegister(register1);
    const auto value2 = vxRegister(register2);
    switch (operation) {
        case BinaryOperation::Assign:
            vxRegister(register1) = value2;
            break;
        case BinaryOperation::Or:
            vxRegister(register1) |= vxRegister(register2);
            break;
        case BinaryOperation::And:
            vxRegister(register1) &= vxRegister(register2);
            break;
        case BinaryOperation::Xor:
            vxRegister(register1) ^= vxRegister(register2);
            break;
        case BinaryOperation::Add:
            vxRegister(register1) += vxRegister(register2);
            vxRegister(VxRegister::VF) = value1 + value2 > 0xFF ? 1 : 0;
            break;
        case BinaryOperation::Subtract:
            vxRegister(register1) -= value2;
            vxRegister(VxRegister::VF) = value1 < value2 ? 1 : 0;
            break;
        case BinaryOperation::ShiftRight:
            vxRegister(register1) = value2 >> 1;
            vxRegister(VxRegister::VF) = value2 & 0x01;
            break;
        case BinaryOperation::ShiftLeft:
            vxRegister(register1) = value2 << 1;
            vxRegister(VxRegister::VF) = value2 & 0x80 ? 1 : 0;
            break;
        case BinaryOperation::SubtractInverted:
            vxRegister(register1) = value2 - value1;
            vxRegister(VxRegister::VF) = value2 < value1 ? 1 : 0;
            break;
    }
}
