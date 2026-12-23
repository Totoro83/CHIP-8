export module Interpreter:Hardware;
import :Registers;
import :Memory;
import :Stack;
import :Timers;
import :Audio;
import :Keys;

namespace chip8 {
    class Hardware {
        public:
            [[nodiscard]] decltype(auto) registers(this auto&& self) noexcept {
                return (self.m_registers);
            }

            [[nodiscard]] decltype(auto) memory(this auto&& self) noexcept {
                return (self.m_memory);
            }

            [[nodiscard]] decltype(auto) stack(this auto&& self) noexcept {
                return (self.m_stack);
            }

            [[nodiscard]] decltype(auto) timers(this auto&& self) noexcept {
                return (self.m_timers);
            }

            [[nodiscard]] decltype(auto) audio(this auto&& self) noexcept {
                return (self.m_audio);
            }

            [[nodiscard]] decltype(auto) keys(this auto&& self) noexcept {
                return (self.m_keys);
            }

        private:
            Registers m_registers { };
            Memory m_memory { };
            Stack m_stack { };
            Timers m_timers { };
            Audio m_audio { };
            Keys m_keys { };
    };
}
