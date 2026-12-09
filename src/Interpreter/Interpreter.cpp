module;
#include <algorithm>
#include <ranges>
module Interpreter;

namespace {
    enum class InstructionNibblePart {
        Bits0To3 = 0,
        Bits4to7 = 4,
        Bits8To11 = 8,
        Bits12To15 = 12
    };

    enum class InstructionBytePart {
        Bits0To7 = 0,
        //Bits8To15 = 8,
    };

    enum class InstructionCategory {
        StoreInVxRegister = 0x6,
        AddToVxRegister = 0x7,
        BinaryOperation = 0x8,
        StoreInIRegister = 0xA,
        InputOutput = 0xF
    };

    uint8_t getNibble(const uint16_t instruction, InstructionNibblePart part) noexcept {
        return (instruction >> static_cast<uint8_t>(part)) & 0xF;
    }

    uint8_t getByte(const uint16_t instruction, InstructionBytePart part) noexcept {
        return (instruction >> static_cast<uint8_t>(part)) & 0xFF;
    }

    VxRegister getRegister(const uint16_t instruction, const InstructionNibblePart part) noexcept {
        return static_cast<VxRegister>(getNibble(instruction, part));
    }

    InstructionCategory GetInstructionCategory(const uint16_t instruction) noexcept {
        return static_cast<InstructionCategory>(getNibble(instruction, InstructionNibblePart::Bits12To15));
    }
}

void Interpreter::execute(const uint16_t instruction) noexcept {
    switch (GetInstructionCategory(instruction)) {
        case InstructionCategory::StoreInVxRegister: {
            const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
            vxRegister(reg) = instruction & 0xFF;
            break;
        }
        case InstructionCategory::AddToVxRegister: {
            const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
            vxRegister(reg) += instruction & 0xFF;
            break;
        }
        case InstructionCategory::BinaryOperation: {
            const auto reg1 { getRegister(instruction, InstructionNibblePart::Bits8To11) };
            const auto reg2 { getRegister(instruction, InstructionNibblePart::Bits4to7) };
            const auto operation = static_cast<BinaryOperation>(
                getNibble(instruction, InstructionNibblePart::Bits0To3));
            executeBinaryOperation(operation, reg1, reg2);
            break;
        }
        case InstructionCategory::StoreInIRegister: {
            const auto address { instruction & 0xFFF };
            iRegister() = address;
            break;
        }
        case InstructionCategory::InputOutput:
            const auto type { getByte(instruction, InstructionBytePart::Bits0To7) };
            const auto reg { static_cast<VxRegister>(getNibble(instruction, InstructionNibblePart::Bits8To11)) };
            executeInputOutputOperation(static_cast<InputOutputOperation>(type), reg);
            break;
    }
}

void Interpreter::executeBinaryOperation(const BinaryOperation operation,
                                         const VxRegister register1,
                                         const VxRegister register2) noexcept {
    const auto value1 = vxRegister(register1);
    const auto value2 = vxRegister(register2);
    switch (operation) {
        case BinaryOperation::Assign:
            vxRegister(register1) = value2;
            break;
        case BinaryOperation::Or:
            vxRegister(register1) |= vxRegister(register2);
            break;
        case BinaryOperation::And:
            vxRegister(register1) &= vxRegister(register2);
            break;
        case BinaryOperation::Xor:
            vxRegister(register1) ^= vxRegister(register2);
            break;
        case BinaryOperation::Add:
            vxRegister(register1) += vxRegister(register2);
            vxRegister(VxRegister::VF) = value1 + value2 > 0xFF ? 1 : 0;
            break;
        case BinaryOperation::Subtract:
            vxRegister(register1) -= value2;
            vxRegister(VxRegister::VF) = value1 < value2 ? 1 : 0;
            break;
        case BinaryOperation::ShiftRight:
            vxRegister(register1) = value2 >> 1;
            vxRegister(VxRegister::VF) = value2 & 0x01;
            break;
        case BinaryOperation::ShiftLeft:
            vxRegister(register1) = value2 << 1;
            vxRegister(VxRegister::VF) = value2 & 0x80 ? 1 : 0;
            break;
        case BinaryOperation::SubtractInverted:
            vxRegister(register1) = value2 - value1;
            vxRegister(VxRegister::VF) = value2 < value1 ? 1 : 0;
            break;
    }
}

void Interpreter::executeInputOutputOperation(const InputOutputOperation operation, const VxRegister reg) noexcept {
    switch (operation) {
        case InputOutputOperation::IncrementIRegister:
            iRegister() += vxRegister(reg);
            break;
        case InputOutputOperation::StoreInMemory:
            copyBetweenRegistersAndMemory(MemoryCopyDirection::ToMemory, reg);
            break;
        case InputOutputOperation::ReadFromMemory:
            copyBetweenRegistersAndMemory(MemoryCopyDirection::ToRegister, reg);
            break;
        case InputOutputOperation::GetDigitSpriteAddress:
            iRegister() = vxRegister(reg) * 5;
            break;
    }
}

void Interpreter::copyBetweenRegistersAndMemory(const MemoryCopyDirection direction,
                                                const VxRegister lastRegister) noexcept {
    const uint16_t memorySize = m_memory.size();
    const uint16_t address = std::min(iRegister(), memorySize);

    auto copy = [this, address, lastRegister](auto source, auto destination) {
        const auto availableMemory = memorySize - address;
        const auto elementCount = std::min(static_cast<uint16_t>(lastRegister) + 1, availableMemory);
        std::ranges::copy(std::ranges::subrange(source, source + elementCount), destination);
        iRegister() += elementCount;
    };

    const auto registers = m_vxRegisters.begin();
    const auto memory = m_memory.begin() + address;
    if (direction == MemoryCopyDirection::ToMemory) {
        copy(registers, memory);
    } else {
        copy(memory, registers);
    }
}
