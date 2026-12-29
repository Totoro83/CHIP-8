module Interpreter:GenericInstructionExecutor;
import :Hardware;
import :AdditionalInstructionEffect;

namespace chip8 {
    class GenericInstructionExecutor {
        public:
            explicit GenericInstructionExecutor(Hardware& hardware) : m_hardware { hardware } { }

        protected:
            [[nodiscard]] Hardware& hardware() const noexcept {
                return m_hardware;
            }

            [[nodiscard]] Registers& registers() const noexcept {
                return m_hardware.registers();
            }

            [[nodiscard]] Memory& memory() const noexcept {
                return m_hardware.memory();
            }

            [[nodiscard]] Stack& stack() const noexcept {
                return m_hardware.stack();
            }

            [[nodiscard]] Timers& timers() const noexcept {
                return m_hardware.timers();
            }

            [[nodiscard]] Audio& audio() const noexcept {
                return m_hardware.audio();
            }

            [[nodiscard]] Screen& screen() const noexcept {
                return m_hardware.screen();
            }

            [[nodiscard]] Keys& keys() const noexcept {
                return m_hardware.keys();
            }

        private:
            Hardware& m_hardware;
    };
}
