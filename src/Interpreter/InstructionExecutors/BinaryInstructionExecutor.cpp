module Interpreter;
import :BinaryInstructionExecutor;

namespace chip8 {
    void BinaryInstructionExecutor::operator()(const BinaryOperation operation, const VxRegister register1,
                                               const VxRegister register2) const noexcept {
        const auto value1 = registers().vx(register1);
        const auto value2 = registers().vx(register2);
        switch (operation) {
            case BinaryOperation::Assign:
                registers().vx(register1) = value2;
                break;
            case BinaryOperation::Or:
                registers().vx(register1) |= registers().vx(register2);
                break;
            case BinaryOperation::And:
                registers().vx(register1) &= registers().vx(register2);
                break;
            case BinaryOperation::Xor:
                registers().vx(register1) ^= registers().vx(register2);
                break;
            case BinaryOperation::Add:
                registers().vx(register1) += registers().vx(register2);
                registers().vx(VxRegister::VF) = value1 + value2 > 0xFF ? 1 : 0;
                break;
            case BinaryOperation::Subtract:
                registers().vx(register1) -= value2;
                registers().vx(VxRegister::VF) = value1 < value2 ? 0 : 1;
                break;
            case BinaryOperation::ShiftRight: {
                const auto value = m_quirks == Quirks::ShiftQuirk ? value1 : value2;
                registers().vx(register1) = value >> 1;
                registers().vx(VxRegister::VF) = value & 0x01;
                break;
            }
            case BinaryOperation::SubtractInverted:
                registers().vx(register1) = value2 - value1;
                registers().vx(VxRegister::VF) = value2 < value1 ? 0 : 1;
                break;
            case BinaryOperation::ShiftLeft: {
                const auto value = m_quirks == Quirks::ShiftQuirk ? value1 : value2;
                registers().vx(register1) = value << 1;
                registers().vx(VxRegister::VF) = value & 0x80 ? 1 : 0;
                break;
            }
        }
    }
}
