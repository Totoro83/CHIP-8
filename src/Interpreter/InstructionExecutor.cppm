export module Interpreter:InstructionExecutor;
import :Memory;
import :Registers;

namespace chip8 {
    class InstructionExecutor final {
        public:
            InstructionExecutor(Registers& registers, Memory& memory) :
                m_registers(registers), m_memory(memory) { }

            void operator()(uint16_t instruction) const noexcept;

        private:
            Registers& m_registers;
            Memory& m_memory;
    };
}
