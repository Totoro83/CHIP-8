module;
#include <stack>
export module Interpreter:InstructionExecutor;
import :GenericInstructionExecutor;

namespace chip8 {
    class InstructionExecutor final : GenericInstructionExecutor {
        public:
            explicit InstructionExecutor(Hardware& hardware) : GenericInstructionExecutor(hardware) { }

            AdditionalInstructionEffect operator()(uint16_t instruction) const noexcept;
    };
}
