module;
#include <cstdint>
module Interpreter;
import :InstructionDecoding;
import :BinaryInstructionExecutor;
import :InputOutputInstructionExecutor;
import :MiscellaneousInstructionExecutor;
import :KeysInstructionExecutor;

namespace chip8 {
    AdditionalInstructionEffect InstructionExecutor::operator()(const uint16_t instruction) const noexcept {
        switch (getInstructionCategory(instruction)) {
            case InstructionCategory::Miscellaneous: {
                const auto operation = static_cast<MiscellaneousOperation>(
                    getByte(instruction, InstructionBytePart::Bits0To7));
                const MiscellaneousInstructionExecutor executor { hardware() };
                return executor(operation);
            }
            case InstructionCategory::DrawSprite: {
                const auto screen2D = screen().view2D();
                const auto register1 = getRegister(instruction, InstructionNibblePart::Bits8To11);
                const auto register2 = getRegister(instruction, InstructionNibblePart::Bits4to7);
                const auto positionX = registers().vx(register1);
                const auto positionY = registers().vx(register2);
                const auto height = getNibble(instruction, InstructionNibblePart::Bits0To3);
                bool hasUnsetPixels = false;

                for (int y = 0; y < height; ++y) {
                    if (positionY + y >= screen().height) {
                        break;
                    }

                    const int rowPointer = registers().i() + y;
                    if (rowPointer >= memory().size()) {
                        break;
                    }
                    const auto row = memory().at(rowPointer);

                    for (int x = 0; x < 8; ++x) {
                        if (positionX + x >= screen().width) {
                            break;
                        }
                        const bool valueToWrite = ((row << x) & 0b1000'0000) != 0;
                        const auto& pixel = screen2D[positionX + x, positionY + y];
                        const auto previousPixel = pixel;
                        screen2D[positionX + x, positionY + y] ^= valueToWrite;
                        hasUnsetPixels |= previousPixel && !pixel;
                    }
                }

                registers().vx(VxRegister::VF) = hasUnsetPixels ? 1 : 0;
                break;
            }
            case InstructionCategory::AbsoluteJump: {
                const auto address = getAddress(instruction);
                registers().programCounter() = address;
                return AdditionalInstructionEffect::DontIncrementProgramCounter;
            }
            case InstructionCategory::StartSubroutine: {
                const auto address = getAddress(instruction);
                stack().push(registers().programCounter());
                registers().programCounter() = address;
                return AdditionalInstructionEffect::DontIncrementProgramCounter;
            }
            case InstructionCategory::SkipIfEqualToValue: {
                const auto value = getByte(instruction, InstructionBytePart::Bits0To7);
                const auto reg = getRegister(instruction, InstructionNibblePart::Bits8To11);
                if (registers().vx(reg) == value) {
                    return AdditionalInstructionEffect::SkipNextInstruction;
                }
                break;
            }
            case InstructionCategory::SkipIfNotEqualToValue: {
                const auto value = getByte(instruction, InstructionBytePart::Bits0To7);
                const auto reg = getRegister(instruction, InstructionNibblePart::Bits8To11);
                if (registers().vx(reg) != value) {
                    return AdditionalInstructionEffect::SkipNextInstruction;
                }
                break;
            }
            case InstructionCategory::SkipIfEqualToRegister: {
                const auto register1 = getRegister(instruction, InstructionNibblePart::Bits8To11);
                const auto register2 = getRegister(instruction, InstructionNibblePart::Bits4to7);
                unsigned char val1 = registers().vx(register1);
                unsigned char val2 = registers().vx(register2);
                if (val1 == val2) {
                    return AdditionalInstructionEffect::SkipNextInstruction;
                }
                break;
            }
            case InstructionCategory::StoreInVxRegister: {
                const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                const auto value { getByte(instruction, InstructionBytePart::Bits0To7) };
                registers().vx(reg) = value;
                break;
            }
            case InstructionCategory::AddToVxRegister: {
                const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                const auto value { getByte(instruction, InstructionBytePart::Bits0To7) };
                registers().vx(reg) += value;
                break;
            }
            case InstructionCategory::BinaryOperation: {
                const auto reg1 { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                const auto reg2 { getRegister(instruction, InstructionNibblePart::Bits4to7) };
                const auto operation = static_cast<BinaryOperation>(
                    getNibble(instruction, InstructionNibblePart::Bits0To3));
                const BinaryInstructionExecutor executor { hardware() };
                executor(operation, reg1, reg2);
                break;
            }
            case InstructionCategory::SkipIfNotEqualToRegister: {
                const auto register1 = getRegister(instruction, InstructionNibblePart::Bits8To11);
                const auto register2 = getRegister(instruction, InstructionNibblePart::Bits4to7);
                unsigned char val1 = registers().vx(register1);
                unsigned char val2 = registers().vx(register2);
                if (val1 != val2) {
                    return AdditionalInstructionEffect::SkipNextInstruction;
                }
                break;
            }
            case InstructionCategory::StoreInIRegister: {
                const auto address { getAddress(instruction) };
                registers().i() = address;
                break;
            }
            case InstructionCategory::IndexedJump: {
                const auto address = getAddress(instruction);
                registers().programCounter() = (address + registers().vx(VxRegister::V0)) % memory().size();
                return AdditionalInstructionEffect::DontIncrementProgramCounter;
            }
            case InstructionCategory::GenerateRandomNumber: {
                const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                const auto mask = getByte(instruction, InstructionBytePart::Bits0To7);
                registers().vx(reg) = m_randomGeneratorFunction() & mask;
                break;
            }
            case InstructionCategory::Keys: {
                const auto reg { getRegister(instruction, InstructionNibblePart::Bits8To11) };
                const auto type { getByte(instruction, InstructionBytePart::Bits0To7) };
                const KeysInstructionExecutor executor { hardware() };
                return executor(static_cast<KeyOperation>(type), reg);
            }
            case InstructionCategory::InputOutput: {
                const auto type { getByte(instruction, InstructionBytePart::Bits0To7) };
                const auto reg { static_cast<VxRegister>(getNibble(instruction, InstructionNibblePart::Bits8To11)) };
                const InputOutputInstructionExecutor executor { hardware() };
                return executor(static_cast<InputOutputOperation>(type), reg);
            }
        }
        return AdditionalInstructionEffect::None;
    }
}
