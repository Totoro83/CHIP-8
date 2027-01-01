export module Interpreter:BinaryInstructionExecutor;
import :GenericInstructionExecutor;
import :Quirks;

namespace chip8 {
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

    class BinaryInstructionExecutor final : GenericInstructionExecutor {
        public:
            BinaryInstructionExecutor(Hardware& hardware, Quirks quirks) :
                GenericInstructionExecutor { hardware }, m_quirks(quirks) { }

            void operator()(BinaryOperation operation, VxRegister register1, VxRegister register2) const noexcept;
            Quirks m_quirks;
    };
}
