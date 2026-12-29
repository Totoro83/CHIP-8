module;
#include <algorithm>
#include <chrono>
module Interpreter;
import :InputOutputInstructionExecutor;

namespace chip8 {
    using sixtiethsOfSecond = std::chrono::duration<uint8_t, std::ratio<1, 60>>;

    AdditionalInstructionEffect InputOutputInstructionExecutor::operator()(const InputOutputOperation operation,
                                                                           const VxRegister reg) const noexcept {
        switch (operation) {
            case InputOutputOperation::SetDelayTimer: {
                const sixtiethsOfSecond duration { registers().vx(reg) };
                timers().timer(Timer::Delay) = duration;
                break;
            }
            case InputOutputOperation::GetDelayTimer: {
                const auto delayTimerDuration = timers().timer(Timer::Delay);
                const auto sixtiethsOfSecondsInDelayTimer = std::chrono::ceil<sixtiethsOfSecond>(delayTimerDuration);
                registers().vx(reg) = sixtiethsOfSecondsInDelayTimer.count();
                break;
            }
            case InputOutputOperation::SetSoundTimer: {
                const sixtiethsOfSecond duration { registers().vx(reg) };
                timers().timer(Timer::Sound) = duration;
                if (duration.count() >= 2) {
                    audio().isPlayingSound() = true;
                }
                break;
            }
            case InputOutputOperation::IncrementIRegister:
                registers().i() += registers().vx(reg);
                break;
            case InputOutputOperation::StoreInMemory:
                copyBetweenRegistersAndMemory(MemoryCopyDirection::ToMemory, reg);
                break;
            case InputOutputOperation::ReadFromMemory:
                copyBetweenRegistersAndMemory(MemoryCopyDirection::ToRegister, reg);
                break;
            case InputOutputOperation::GetDigitSpriteAddress:
                registers().i() = registers().vx(reg) * 5;
                break;
            case InputOutputOperation::ExtractBCD: {
                uint8_t value = registers().vx(reg);
                const uint16_t address = registers().i();
                for (int i = 2; i >= 0; --i) {
                    if (memory().size() > address + i)
                        memory().at(address + i) = value % 10;
                    value /= 10;
                }
                break;
            }
            case InputOutputOperation::WaitForKeyPress: {
                for (auto keyIndex = 0; keyIndex < 0x10; ++keyIndex) {
                    const auto key = static_cast<Key>(keyIndex);

                    if (!keys().isKeySet(key) && keys().wasKeySet(key)) {
                        registers().vx(reg) = keyIndex;
                        return AdditionalInstructionEffect::None;
                    }
                }
                return AdditionalInstructionEffect::DontIncrementProgramCounter;
            }
        }
        return AdditionalInstructionEffect::None;
    }

    void InputOutputInstructionExecutor::copyBetweenRegistersAndMemory(const MemoryCopyDirection direction,
                                                                       const VxRegister lastRegister) const noexcept {
        const uint16_t memorySize = memory().size();
        const uint16_t address = std::min(registers().i(), memorySize);

        auto copy = [this, address, lastRegister, memorySize](auto source, auto destination) {
            const auto availableMemory = memorySize - address;
            const auto elementCount = std::min(static_cast<uint16_t>(lastRegister) + 1, availableMemory);
            std::ranges::copy(std::ranges::subrange(source, source + elementCount), destination);
            registers().i() += elementCount;
        };

        const auto regs = registers().getVxRange().begin();
        const auto destination = memory().begin() + address;
        if (direction == MemoryCopyDirection::ToMemory) {
            copy(regs, destination);
        } else {
            copy(destination, regs);
        }
    }
}
