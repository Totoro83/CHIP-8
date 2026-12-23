export module Interpreter:KeysInstructionExecutor;
import :Registers;
import :GenericInstructionExecutor;

namespace chip8 {
    enum class KeyOperation {
        SkipIfKeyPressed = 0x9E,
    };

    class KeysInstructionExecutor final : public GenericInstructionExecutor {
        public:
            explicit KeysInstructionExecutor(Hardware& hardware) : GenericInstructionExecutor(hardware) { }

            AdditionalInstructionEffect operator()(KeyOperation operation, VxRegister reg) const noexcept;
    };
}
