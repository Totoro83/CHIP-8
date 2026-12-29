module Interpreter;
import :KeysInstructionExecutor;

namespace chip8 {
    AdditionalInstructionEffect KeysInstructionExecutor::operator()(const KeyOperation operation,
                                                                    const VxRegister reg) const noexcept {
        const auto key = static_cast<Key>(registers().vx(reg));
        const bool isPressed = hardware().keys().isKeySet(key);
        switch (operation) {
            case KeyOperation::SkipIfKeyPressed:
                if (isPressed) {
                    return AdditionalInstructionEffect::SkipNextInstruction;
                }
                break;
            case KeyOperation::SkipIfKeyNotPressed:
                if (!isPressed) {
                    return AdditionalInstructionEffect::SkipNextInstruction;
                }
                break;
        }
        return AdditionalInstructionEffect::None;
    }
}
