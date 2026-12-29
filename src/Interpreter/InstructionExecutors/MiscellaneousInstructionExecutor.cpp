module Interpreter;
import :MiscellaneousInstructionExecutor;
import :AdditionalInstructionEffect;

namespace chip8 {
    AdditionalInstructionEffect MiscellaneousInstructionExecutor::operator()(
        const MiscellaneousOperation operation) const noexcept {
        switch (operation) {
            case MiscellaneousOperation::ClearScreen: {
                screen().fill(false);
                break;
            }
            case MiscellaneousOperation::ReturnFromSubroutine: {
                if (!stack().empty()) {
                    registers().programCounter() = stack().top() + 2;
                    stack().pop();
                    return AdditionalInstructionEffect::DontIncrementProgramCounter;
                }
            }
        }
        return AdditionalInstructionEffect::None;
    }
}
