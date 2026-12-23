export module Interpreter:MiscellaneousInstructionExecutor;
import :GenericInstructionExecutor;

namespace chip8 {
    enum class MiscellaneousOperation {
        ClearScreen = 0xE0,
        ReturnFromSubroutine = 0xEE,
    };

    class MiscellaneousInstructionExecutor final : public GenericInstructionExecutor {
        public:
            explicit MiscellaneousInstructionExecutor(Hardware& hardware) : GenericInstructionExecutor { hardware } { }

            AdditionalInstructionEffect operator()(MiscellaneousOperation operation) const noexcept;
    };
}
