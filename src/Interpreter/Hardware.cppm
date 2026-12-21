export module Interpreter:Hardware;
import :Registers;
import :Memory;
import :Stack;
import :Timers;

namespace chip8 {
    class Hardware {
        public:
            decltype(auto) registers(this auto&& self) noexcept {
                return (self.m_registers);
            }

            decltype(auto) memory(this auto&& self) noexcept {
                return (self.m_memory);
            }

            decltype(auto) stack(this auto&& self) noexcept {
                return (self.m_stack);
            }

            decltype(auto) timers(this auto&& self) noexcept {
                return (self.m_timers);
            }

        private:
            Registers m_registers { };
            Memory m_memory { };
            Stack m_stack { };
            Timers m_timers { };
    };
}
