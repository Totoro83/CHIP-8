module;
#include <chrono>
#include <functional>
#include <mdspan>
#include <random>
#include <ratio>
#include <utility>
export module Interpreter;
export import :InstructionExecutor;
export import :Hardware;
export import :MemoryMap;
export import :Registers;
export import :Keys;
export import :Timers;
export import : Screen;
export import :AdditionalInstructionEffect;

namespace chip8 {
    /** @brief The class representing the interpreter. */
    export class Interpreter final {
        public:
            /** @brief The type representing time intervals in the interpreter. */
            using Duration = std::chrono::duration<uintmax_t, std::ratio<1, 3'000'000'000>>;

            explicit Interpreter(const Duration instructionDuration,
                                 std::function<uint8_t()> generator) :
                m_randomGeneratorFunction { std::move(generator) }, m_instructionDuration(instructionDuration) { }

            /**
             * @brief Retrieves the reference to the value of the specified Vx register.
             *
             * @note the register value should be used immediately, before any other interpreter functionality is used
             */
            [[nodiscard]] decltype(auto) vxRegister(this auto&& self, const VxRegister accessedRegister) noexcept {
                return self.m_hardware.registers().vx(accessedRegister);
            }

            /**
             * @brief Retrieves the reference to the value of the I register.
             *
             * @note The I register value should be used immediately, before any other interpreter functionality is used.
             * @note Don't write any value outside the range 0x000-0xFFF
             */
            [[nodiscard]] decltype(auto) iRegister(this auto&& self) noexcept {
                return self.m_hardware.registers().i();
            }

            /**
             * @brief Retrieves the reference to the value of the memory cell at the specified address.
             *
             * @throws std::out_of_range if the address is out of range (greater than 0xFFF).
             *
             * @note The memory cell value should be used immediately, before any other interpreter functionality is used.
             */
            [[nodiscard]] decltype(auto) memoryCell(this auto&& self, const uint16_t address) {
                return self.m_hardware.memory().at(address);
            }

            /**
             * @brief Retrieves the range of memory cells where the application resides.
             *
             * @note The range should be used immediately, before any other interpreter functionality is used.
             */
            [[nodiscard]] decltype(auto) getDataRange(this auto&& self) noexcept {
                return self.m_hardware.memory().getDataRange();
            }

            /**
             * @brief Retrieves the reference to the value of the program counter.
             *
             * @note The program counter value should be used immediately, before any other interpreter functionality
             *       is used.
             */
            [[nodiscard]] decltype(auto) programCounter(this auto&& self) noexcept {
                return self.m_hardware.registers().programCounter();
            }

            /** @brief Retrieves the reference to one of the timer's remaining time */
            [[nodiscard]] decltype(auto) timer(this auto&& self, const Timer askedTimer) noexcept {
                return self.m_hardware.timers().timer(askedTimer);
            }

            /**
             * @brief Execute an instruction
             *
             * @return Additional effects during the normal fetch-and-execute cycle.
             */
            AdditionalInstructionEffect execute(const uint16_t instruction) noexcept {
                const auto executor = InstructionExecutor { m_hardware, m_randomGeneratorFunction };
                return executor(instruction);
            }

            /** @brief Retrieves the reference to the stack of the interpreter. */
            [[nodiscard]] decltype(auto) stack() noexcept {
                return m_hardware.stack();
            }

            /** @brief Returns the duration of a single instruction execution */
            [[nodiscard]] Duration instructionDuration() const noexcept {
                return m_instructionDuration;
            }

            /** @brief Set a key with a specific value */
            void setKey(const Key key, const bool value) {
                m_hardware.keys().setKey(key, value);
            }

            /** @brief Returns if a key is set */
            [[nodiscard]] bool isKeySet(const Key key) const {
                return m_hardware.keys().isKeySet(key);
            }

            /** @brief Returns the current sound status */
            [[nodiscard]] bool isPlayingSound() const noexcept {
                return m_hardware.audio().isPlayingSound();
            }

            /** @brief Fetch and execute an instruction, advancing the program counter accordingly */
            void fetchAndExecute() noexcept;

            /** @brief Simulates execution for the specified time interval */
            void simulateFor(Duration timeInterval) noexcept;

            [[nodiscard]]
            decltype(auto) getScreenData(this auto&& self) noexcept {
                return self.m_hardware.screen();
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

            Hardware m_hardware { };
            std::function<uint8_t()> m_randomGeneratorFunction;
            Duration m_notConsumedTime { };
            Duration m_instructionDuration;
    };
}
