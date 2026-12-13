export module Interpreter:InstructionExecutor;
import :Memory;
import :Registers;

namespace chip8 {
    /**
     * @brief Specifies additional effects during the normal fetch-and-execute cycle.
     */
    export enum class AdditionalInstructionEffect {
        /**
         * @brief No additional effect.
         */
        None,

        /**
         * @brief Skip the next instruction.
         */
        SkipNextInstruction,

        /**
         * @brief Don't increment the program counter after executing the instruction.
         */
        DontIncrementProgramCounter,
    };

    class InstructionExecutor final {
        public:
            InstructionExecutor(Registers& registers, Memory& memory) :
                m_registers(registers), m_memory(memory) { }

            AdditionalInstructionEffect operator()(uint16_t instruction) const noexcept;

        private:
            Registers& m_registers;
            Memory& m_memory;
    };
}
