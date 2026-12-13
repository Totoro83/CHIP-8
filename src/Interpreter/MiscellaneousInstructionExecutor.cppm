module;
#include <stack>
export module Interpreter:MiscellaneousInstructionExecutor;
import :AdditionalInstructionEffect;
import :Registers;
import :Stack;

namespace chip8 {
    enum class MiscellaneousOperation {
        ReturnFromSubroutine = 0xEE,
    };

    class MiscellaneousInstructionExecutor final {
        public:
            explicit MiscellaneousInstructionExecutor(Registers& registers, Stack& stack) :
                m_registers(registers), m_stack(stack) { }

            AdditionalInstructionEffect operator()(MiscellaneousOperation operation) const noexcept;

        private:
            Registers& m_registers;
            Stack& m_stack;
    };
}
