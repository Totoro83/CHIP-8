module;
#include <array>
#include <utility>
export module Interpreter;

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
 * @brief The class representing the interpreter.
 */
export class Interpreter final {
    public:
        /**
         * @brief Retrieves the reference to the value of the specified Vx register.
         *
         * @note the register value should be used immediately, before any other interpreter functionality is used
         */
        decltype(auto) vxRegister(this auto&& self, const VxRegister accessedRegister) noexcept {
            return self.m_vxRegisters.at(static_cast<int>(accessedRegister));
        }

        /**
         * @brief Retrieves the reference to the value of the I register.
         *
         * @note The I register value should be used immediately, before any other interpreter functionality is used.
         * @note Don't write any value outside the range 0x000-0xFFF
         */
        decltype(auto) iRegister(this auto&& self) noexcept {
            return (self.m_iRegister);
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

        decltype(auto) dataRange(this auto&& self) noexcept {
            constexpr size_t dataStart = 0x200;
            return std::ranges::subrange(self.m_memory.begin() + dataStart, self.m_memory.end());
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

        void executeBinaryOperation(BinaryOperation operation, VxRegister register1, VxRegister register2) noexcept;
        void executeInputOutputOperation(InputOutputOperation operation, VxRegister reg) noexcept;
        void copyBetweenRegistersAndMemory(MemoryCopyDirection direction, VxRegister lastRegister) noexcept;

        std::array<uint8_t, static_cast<int>(VxRegister::VF) + 1> m_vxRegisters { };
        uint16_t m_iRegister { };
        std::array<uint8_t, 0x1000> m_memory {
            0xF0, 0x90, 0x90, 0x90, 0xF0,
            0x20, 0x60, 0x20, 0x20, 0x70,
            0xF0, 0x10, 0xF0, 0x80, 0xF0,
            0xF0, 0x10, 0xF0, 0x10, 0xF0,
            0x90, 0x90, 0xF0, 0x10, 0x10,
            0xF0, 0x80, 0xF0, 0x10, 0xF0,
            0xF0, 0x80, 0xF0, 0x90, 0xF0,
            0xF0, 0x10, 0x20, 0x40, 0x40,
            0xF0, 0x90, 0xF0, 0x90, 0xF0,
            0xF0, 0x90, 0xF0, 0x10, 0xF0,
            0xF0, 0x90, 0xF0, 0x90, 0x90,
            0xE0, 0x90, 0xE0, 0x90, 0xE0,
            0xF0, 0x80, 0x80, 0x80, 0xF0,
            0xE0, 0x90, 0x90, 0x90, 0xE0,
            0xF0, 0x80, 0xF0, 0x80, 0xF0,
            0xF0, 0x80, 0xF0, 0x80, 0x80,
        };
};
