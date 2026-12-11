module;
#include <algorithm>
module Interpreter;
import :InputOutputInstructionExecutor;

namespace chip8 {
    void InputOutputInstructionExecutor::operator()(const InputOutputOperation operation,
                                                    const VxRegister reg) const noexcept {
        switch (operation) {
            case InputOutputOperation::IncrementIRegister:
                m_registers.i() += m_registers.vx(reg);
                break;
            case InputOutputOperation::StoreInMemory:
                copyBetweenRegistersAndMemory(MemoryCopyDirection::ToMemory, reg);
                break;
            case InputOutputOperation::ReadFromMemory:
                copyBetweenRegistersAndMemory(MemoryCopyDirection::ToRegister, reg);
                break;
            case InputOutputOperation::GetDigitSpriteAddress:
                m_registers.i() = m_registers.vx(reg) * 5;
                break;
            case InputOutputOperation::ExtractBCD: {
                uint8_t value = m_registers.vx(reg);
                const uint16_t address = m_registers.i();
                for (int i = 2; i >= 0; --i) {
                    if (m_memory.size() > address + i)
                        m_memory.at(address + i) = value % 10;
                    value /= 10;
                }
            }
            break;
        }
    }

    void InputOutputInstructionExecutor::copyBetweenRegistersAndMemory(const MemoryCopyDirection direction,
                                                                       const VxRegister lastRegister) const noexcept {
        const uint16_t memorySize = m_memory.size();
        const uint16_t address = std::min(m_registers.i(), memorySize);

        auto copy = [this, address, lastRegister, memorySize](auto source, auto destination) {
            const auto availableMemory = memorySize - address;
            const auto elementCount = std::min(static_cast<uint16_t>(lastRegister) + 1, availableMemory);
            std::ranges::copy(std::ranges::subrange(source, source + elementCount), destination);
            m_registers.i() += elementCount;
        };

        const auto regs = m_registers.getVxRange().begin();
        const auto memory = m_memory.begin() + address;
        if (direction == MemoryCopyDirection::ToMemory) {
            copy(regs, memory);
        } else {
            copy(memory, regs);
        }
    }
}
