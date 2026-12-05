module Emulator;

import :CPU;

void CPU::execute(const uint16_t instruction) noexcept {
    const auto reg { static_cast<VxRegister>((instruction >> 8) & 0xF) };
    const uint8_t value { static_cast<uint8_t>(instruction & 0xFF) };
    vxRegister(reg) = value;
}
