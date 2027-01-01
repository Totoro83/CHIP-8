module;
#include <ranges>
#include <concepts>
#include <chrono>
#include <limits>
#include <functional>
export module InterpreterTestUtilities;
import Interpreter;

export namespace chip8 {
    using sixtiethsOfSecond = std::chrono::duration<uintmax_t, std::ratio<1, 60>>;

    uint8_t zeroNumberGenerator() {
        return 0;
    }

    Interpreter createInterpreter(const Interpreter::Duration instructionDuration,
                                  const Quirks quirks = Quirks::None,
                                  const std::function<uint8_t()>& numberGenerator = zeroNumberGenerator) {
        return Interpreter { instructionDuration, quirks, numberGenerator };
    }

    Interpreter createInterpreter(const Quirks quirks,
                                  const std::function<uint8_t()>& numberGenerator = zeroNumberGenerator) {
        return createInterpreter(std::chrono::microseconds(2), quirks, numberGenerator);
    }

    Interpreter createInterpreter(const std::function<uint8_t()>& numberGenerator = zeroNumberGenerator) {
        return createInterpreter(Quirks::None, numberGenerator);
    }

    template <std::integral StartType, std::integral SizeType = uint16_t>
    decltype(auto) getMemoryRange(Interpreter& interpreter, StartType start, SizeType size = 0xFFF) {
        using Biggest = std::common_type_t<StartType, SizeType>;
        return std::views::iota(static_cast<Biggest>(0), static_cast<Biggest>(size)) | std::views::transform(
                [&interpreter, start](const auto offset) -> decltype(auto) {
                    return interpreter.memoryCell(start + offset);
                });
    }

    template <std::integral StartType, std::integral SizeType = uint8_t>
    decltype(auto) getRegisterRange(Interpreter& interpreter, StartType start, SizeType size = 0xF) {
        using Biggest = std::common_type_t<decltype(start), decltype(size)>;
        return std::views::iota(static_cast<Biggest>(0), static_cast<Biggest>(size)) | std::views::transform(
                [&interpreter, start](const auto offset) -> decltype(auto) {
                    return interpreter.vxRegister(static_cast<VxRegister>(start + offset));
                });
    }

    void loadRom(Interpreter& interpreter, const std::ranges::input_range auto& rom)
        requires std::same_as<std::ranges::range_value_t<decltype(rom)>, uint8_t> {
        auto memory = getMemoryRange(interpreter, MemoryMap::RomStart);
        std::ranges::copy(rom, memory.begin());
    }

    void loadRom(Interpreter& interpreter, const std::ranges::input_range auto& rom)
        requires std::integral<std::ranges::range_value_t<decltype(rom)>>
        && (std::numeric_limits<std::ranges::range_value_t<decltype(rom)>>::max() >=
            std::numeric_limits<uint16_t>::max()) {
        auto memoryRange = getMemoryRange(interpreter, MemoryMap::RomStart);
        auto memory = memoryRange.begin();
        for (const auto value : rom) {
            *memory++ = value >> 8;
            *memory++ = value & 0xFF;
        }
    }
}
