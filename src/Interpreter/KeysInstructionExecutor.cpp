module Interpreter;
import :KeysInstructionExecutor;

namespace chip8 {
    AdditionalInstructionEffect KeysInstructionExecutor::operator()(KeyOperation operation,
                                                                    const VxRegister reg) const noexcept {
        const auto key = static_cast<Key>(registers().vx(reg));
        if (hardware().keys().isKeySet(key)) {
            return AdditionalInstructionEffect::SkipNextInstruction;
        }
        return AdditionalInstructionEffect::None;
    }
}
