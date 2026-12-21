module;
#include <chrono>
module Interpreter;

namespace chip8 {
    void Interpreter::fetchAndExecute() noexcept {
        const auto pc = programCounter();
        const uint16_t instruction = memoryCell(pc) << 8 | memoryCell(pc + 1);
        const auto additionalEffect = execute(instruction);
        if (additionalEffect == AdditionalInstructionEffect::SkipNextInstruction)
            m_hardware.registers().programCounter() += 2;
        if (additionalEffect != AdditionalInstructionEffect::DontIncrementProgramCounter)
            m_hardware.registers().programCounter() += 2;
        m_hardware.registers().programCounter() %= m_hardware.memory().size();
    }

    void Interpreter::simulateFor(const Duration timeInterval) {
        m_notConsumedTime += timeInterval;
        while (m_notConsumedTime >= m_instructionDuration) {
            fetchAndExecute();
            m_notConsumedTime -= m_instructionDuration;
        }
    }
}
