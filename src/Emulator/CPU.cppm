module;
#include <array>
#include <string_view>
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

        /**
         * @brief Retrieves the reference to the value of the I register.
         *
         * @return The reference to the value stored in the I register.
         *
         * @note The I register value should be used immediately, before any other emulator functionality is used.
         * @note Don't write any value outside the range 0x000-0xFFF
         */
        decltype(auto) iRegister(this auto&& self) noexcept {
            return (self.m_iRegister);
        }

        /**
         * @brief execute an instruction
         */
        void execute(uint16_t instruction) noexcept;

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

        void executeBinaryOperation(BinaryOperation operation, VxRegister register1, VxRegister register2) noexcept;

        std::array<uint8_t, static_cast<int>(VxRegister::VF) + 1> m_vxRegisters { };
        uint16_t m_iRegister { };
};
