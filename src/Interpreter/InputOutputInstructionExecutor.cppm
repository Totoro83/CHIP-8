export module Interpreter:InputOutputInstructionExecutor;
import :Registers;
import :Memory;

namespace chip8 {
    enum class InputOutputOperation {
        IncrementIRegister = 0x1E,
        GetDigitSpriteAddress = 0x29,
        ExtractBCD = 0x33,
        StoreInMemory = 0x55,
        ReadFromMemory = 0x65,
    };

    class InputOutputInstructionExecutor {
        public:
            InputOutputInstructionExecutor(Registers& registers, Memory& memory) :
                m_registers(registers), m_memory(memory) { }

            void operator()(InputOutputOperation operation, VxRegister reg) const noexcept;

        private:
            enum class MemoryCopyDirection {
                ToMemory,
                ToRegister,
            };

            void copyBetweenRegistersAndMemory(MemoryCopyDirection direction, VxRegister lastRegister) const noexcept;

            Registers& m_registers;
            Memory& m_memory;
    };
}
