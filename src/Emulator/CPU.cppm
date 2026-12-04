module;
#include <array>
#include <utility>
export module Emulator:CPU;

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

/**
 * @brief The class representing the GPU of the emulator.
 */
export class CPU final {
    public:
        /**
         * @brief Retrieves the reference to the value of the specified Vx register.
         *
         * @return The reference to the value stored in the specified Vx register.
         *
         * @note the register value should be used immediately, before any other emulator functionality is used
         */
        decltype(auto) vxRegister(this auto&& self, const VxRegister accessedRegister) noexcept {
            return self.m_vxRegisters.at(static_cast<int>(accessedRegister));
        }

    private:
        std::array<uint8_t, static_cast<int>(VxRegister::VF) + 1> m_vxRegisters { };
};
