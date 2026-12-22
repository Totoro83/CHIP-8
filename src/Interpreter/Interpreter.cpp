module;
#include <chrono>
module Interpreter;

namespace chip8 {
    void Interpreter::fetchAndExecute() noexcept {
        m_hardware.timers().decrementBy(m_instructionDuration);
        if (m_hardware.timers().timer(Timer::Sound) == Duration::zero()) {
            m_hardware.audio().isPlayingSound() = false;
        }
        const auto pc = programCounter();
        const uint16_t instruction = memoryCell(pc) << 8 | memoryCell(pc + 1);
        const auto additionalEffect = execute(instruction);
        if (additionalEffect == AdditionalInstructionEffect::SkipNextInstruction) {
            programCounter() += 2;
        }
        if (additionalEffect != AdditionalInstructionEffect::DontIncrementProgramCounter) {
            programCounter() += 2;
        }
        programCounter() %= m_hardware.memory().size();
    }

    void Interpreter::simulateFor(const Duration timeInterval) noexcept {
        m_notConsumedTime += timeInterval;
        while (m_notConsumedTime >= m_instructionDuration) {
            fetchAndExecute();
            m_notConsumedTime -= m_instructionDuration;
        }
    }
}
