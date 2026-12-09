export module Interpreter:InstructionExecutor;
import :Memory;
import :Registers;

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

class InstructionExecutor final {
    public:
        InstructionExecutor(Registers& registers, Memory& memory) :
            m_registers(registers), m_memory(memory) { }

        void execute(uint16_t instruction) const noexcept;

    private:
        void executeBinaryOperation(BinaryOperation operation, VxRegister register1,
                                    VxRegister register2) const noexcept;
        void executeInputOutputOperation(InputOutputOperation operation, VxRegister reg) const noexcept;
        void copyBetweenRegistersAndMemory(MemoryCopyDirection direction, VxRegister lastRegister) const noexcept;

        Registers& m_registers;
        Memory& m_memory;
};
