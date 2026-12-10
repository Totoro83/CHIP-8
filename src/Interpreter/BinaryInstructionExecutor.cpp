module Interpreter;
import :BinaryInstructionExecutor;

namespace chip8 {
    void BinaryInstructionExecutor::execute(const BinaryOperation operation,
                                            const VxRegister register1,
                                            const VxRegister register2) const noexcept {
        const auto value1 = m_registers.vx(register1);
        const auto value2 = m_registers.vx(register2);
        switch (operation) {
            case BinaryOperation::Assign:
                m_registers.vx(register1) = value2;
                break;
            case BinaryOperation::Or:
                m_registers.vx(register1) |= m_registers.vx(register2);
                break;
            case BinaryOperation::And:
                m_registers.vx(register1) &= m_registers.vx(register2);
                break;
            case BinaryOperation::Xor:
                m_registers.vx(register1) ^= m_registers.vx(register2);
                break;
            case BinaryOperation::Add:
                m_registers.vx(register1) += m_registers.vx(register2);
                m_registers.vx(VxRegister::VF) = value1 + value2 > 0xFF ? 1 : 0;
                break;
            case BinaryOperation::Subtract:
                m_registers.vx(register1) -= value2;
                m_registers.vx(VxRegister::VF) = value1 < value2 ? 1 : 0;
                break;
            case BinaryOperation::ShiftRight:
                m_registers.vx(register1) = value2 >> 1;
                m_registers.vx(VxRegister::VF) = value2 & 0x01;
                break;
            case BinaryOperation::ShiftLeft:
                m_registers.vx(register1) = value2 << 1;
                m_registers.vx(VxRegister::VF) = value2 & 0x80 ? 1 : 0;
                break;
            case BinaryOperation::SubtractInverted:
                m_registers.vx(register1) = value2 - value1;
                m_registers.vx(VxRegister::VF) = value2 < value1 ? 1 : 0;
                break;
        }
    }
}
