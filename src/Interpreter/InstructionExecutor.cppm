module;
#include <stack>
export module Interpreter:InstructionExecutor;
export import :AdditionalInstructionEffect;
import :Memory;
import :Registers;
import :Stack;

namespace chip8 {
    class InstructionExecutor final {
        public:
            InstructionExecutor(Registers& registers, Memory& memory, Stack& stack) :
                m_registers(registers), m_memory(memory), m_stack(stack) { }

            AdditionalInstructionEffect operator()(uint16_t instruction) const noexcept;

        private:
            Registers& m_registers;
            Memory& m_memory;
            Stack& m_stack;
    };
}
