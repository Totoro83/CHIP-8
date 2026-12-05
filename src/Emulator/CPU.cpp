module Emulator;

import :CPU;

void CPU::execute(const uint16_t instruction) noexcept {
    switch ((instruction >> 12) & 0xF) {
        case 0x6: {
            const auto reg { static_cast<VxRegister>((instruction >> 8) & 0xF) };
            vxRegister(reg) = instruction & 0xFF;
            break;
        }
        case 0x7: {
            const auto reg { static_cast<VxRegister>((instruction >> 8) & 0xF) };
            vxRegister(reg) += instruction & 0xFF;
            break;
        }
        case 0x8: {
            const auto reg1 { static_cast<VxRegister>((instruction >> 8) & 0xF) };
            const auto reg2 { static_cast<VxRegister>((instruction >> 4) & 0xF) };
            switch (instruction & 0xF) {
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
