module;
#include <chrono>
#include <ratio>
export module Interpreter;
export import :Registers;
export import :Memory;
export import :InstructionExecutor;
export import :Stack;

namespace chip8 {
    /** @brief The class representing the interpreter. */
    export template <typename Period = std::micro>
    class Interpreter final {
        public:
            /** @brief The type representing time intervals in the interpreter. */
            using TimeInterval = std::chrono::duration<uintmax_t, Period>;

            /**
             * @brief The starting address of the ROM in memory.
             *
             * Represents the initial memory address where the ROM (Read-Only Memory) is loaded in the system.
             * It is used to set the program counter to the correct starting point for executing the ROM instructions.
             */
            static constexpr uint16_t RomStart = Memory::RomStart;

            explicit Interpreter(TimeInterval instructionDuration = TimeInterval { 1 }) :
                m_instructionDuration(std::move(instructionDuration)) { }

            /**
             * @brief Retrieves the reference to the value of the specified Vx register.
             *
             * @note the register value should be used immediately, before any other interpreter functionality is used
             */
            decltype(auto) vxRegister(this auto&& self, const VxRegister accessedRegister) noexcept {
                return self.m_registers.vx(accessedRegister);
            }

            /**
             * @brief Retrieves the reference to the value of the I register.
             *
             * @note The I register value should be used immediately, before any other interpreter functionality is used.
             * @note Don't write any value outside the range 0x000-0xFFF
             */
            decltype(auto) iRegister(this auto&& self) noexcept {
                return self.m_registers.i();
            }

            /**
             * @brief Retrieves the reference to the value of the memory cell at the specified address.
             *
             * @throws std::out_of_range if the address is out of range (greater than 0xFFF).
             *
             * @note The memory cell value should be used immediately, before any other interpreter functionality is used.
             */
            decltype(auto) memoryCell(this auto&& self, const uint16_t address) {
                return self.m_memory.at(address);
            }

            /**
             * @brief Retrieves the range of memory cells where the application resides.
             *
             * @note The range should be used immediately, before any other interpreter functionality is used.
             */
            decltype(auto) getDataRange(this auto&& self) noexcept {
                return self.m_memory.getDataRange();
            }

            /**
             * @brief Retrieves the reference to the value of the program counter.
             *
             * @note The program counter value should be used immediately, before any other interpreter functionality
             *       is used.
             */
            decltype(auto) programCounter(this auto&& self) noexcept {
                return self.m_registers.programCounter();
            }

            /**
             * @brief Execute an instruction
             *
             * @return Additional effects during the normal fetch-and-execute cycle.
             */
            AdditionalInstructionEffect execute(const uint16_t instruction) noexcept {
                const auto executor = InstructionExecutor { m_registers, m_memory, m_stack };
                return executor(instruction);
            }

            /** @brief Retrieves the reference to the stack of the interpreter. */
            decltype(auto) stack() noexcept {
                return (m_stack);
            }

            /** @brief Fetch and execute an instruction, advancing the program counter accordingly */
            void fetchAndExecute() noexcept {
                const auto pc = programCounter();
                const uint16_t instruction = memoryCell(pc) << 8 | memoryCell(pc + 1);
                const auto additionalEffect = execute(instruction);
                if (additionalEffect == AdditionalInstructionEffect::SkipNextInstruction)
                    m_registers.programCounter() += 2;
                if (additionalEffect != AdditionalInstructionEffect::DontIncrementProgramCounter)
                    m_registers.programCounter() += 2;
                m_registers.programCounter() %= m_memory.size();
            }

            /** @brief Advance the interpreter by the specified time interval */
            void advance(TimeInterval timeInterval) {
                m_notConsumedTime += timeInterval;
                while (m_notConsumedTime >= m_instructionDuration) {
                    fetchAndExecute();
                    m_notConsumedTime -= m_instructionDuration;
                }
            }

        private:
            enum class BinaryOperation {
                Assign = 0x0,
                Or = 0x1,
                And = 0x2,
                Xor = 0x3,
                Add = 0x4,
                Subtract = 0x5,
                ShiftRight = 0x6,
                SubtractInverted = 0x7,
                ShiftLeft = 0xE,
            };

            enum class InputOutputOperation {
                IncrementIRegister = 0x1E,
                GetDigitSpriteAddress = 0x29,
                StoreInMemory = 0x55,
                ReadFromMemory = 0x65,
            };

            enum class MemoryCopyDirection {
                ToMemory,
                ToRegister,
            };

            Registers m_registers { };
            Memory m_memory { };
            Stack m_stack { };
            TimeInterval m_notConsumedTime { };
            TimeInterval m_instructionDuration;
    };
}
