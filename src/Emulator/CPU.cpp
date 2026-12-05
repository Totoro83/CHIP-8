module Emulator;

import :CPU;

void CPU::execute(const uint16_t instruction) noexcept {
    const uint8_t opcode = static_cast<uint8_t>((instruction >> 12) & 0xFF);
    const auto reg { static_cast<VxRegister>((instruction >> 8) & 0xF) };
    const uint8_t value { static_cast<uint8_t>(instruction & 0xFF) };
    if (opcode == 0x7)
        vxRegister(reg) += value;
    else
        vxRegister(reg) = value;
}
