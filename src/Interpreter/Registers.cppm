module;
#include <array>
#include <ranges>
export module Interpreter:Registers;
import :Memory;

namespace chip8 {
    export enum class VxRegister {
        V0 = 0,
        V1,
        V2,
        V3,
        V4,
        V5,
        V6,
        V7,
        V8,
        V9,
        VA,
        VB,
        VC,
        VD,
        VE,
        VF
    };

    class Registers final {
        public:
            [[nodiscard]] decltype(auto) vx(this auto&& self, const VxRegister accessedRegister) noexcept {
                return self.m_vxRegisters.at(static_cast<int>(accessedRegister));
            }

            /// @note Don't write any value outside the range 0x000-0xFFF
            [[nodiscard]] decltype(auto) i(this auto&& self) noexcept {
                return (self.m_iRegister);
            }

            [[nodiscard]] auto getVxRange(this auto&& self) noexcept {
                return std::ranges::subrange(self.m_vxRegisters.begin(), self.m_vxRegisters.end());
            }

            [[nodiscard]] decltype(auto) programCounter(this auto&& self) noexcept {
                return (self.m_programCounter);
            }

        private:
            std::array<uint8_t, static_cast<size_t>(VxRegister::VF) + 1> m_vxRegisters { };
            uint16_t m_iRegister { };
            uint16_t m_programCounter { Memory::RomStart };
    };
}
