module Interpreter;
import :MiscellaneousInstructionExecutor;
import :AdditionalInstructionEffect;

namespace chip8 {
    AdditionalInstructionEffect MiscellaneousInstructionExecutor::operator()(
        const MiscellaneousOperation operation) const noexcept {
        switch (operation) {
            case MiscellaneousOperation::ReturnFromSubroutine: {
                if (!m_stack.empty()) {
                    m_registers.programCounter() = m_stack.top();
                    m_stack.pop();
                    return AdditionalInstructionEffect::DontIncrementProgramCounter;
                }
            }
        }
        return AdditionalInstructionEffect::None;
    }
}
