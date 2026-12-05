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
            switch (getNibble(instruction, InstructionPart::Bits0To3)) {
                case 0x1:
                    vxRegister(reg1) |= vxRegister(reg2);
                    break;
                case 0x2:
                    vxRegister(reg1) &= vxRegister(reg2);
                    break;
                case 0x3:
                    vxRegister(reg1) ^= vxRegister(reg2);
                    break;
            }
            break;
        }
    }
}
