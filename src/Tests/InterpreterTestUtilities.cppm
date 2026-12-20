module;
#include <ranges>
export module InterpreterTestUtilities;
import Interpreter;

export namespace chip8 {
    template <typename Period, std::integral StartType, std::integral SizeType = uint16_t>
    decltype(auto) getMemoryRange(Interpreter<Period>& interpreter, StartType start, SizeType size = 0xFFF) {
        using Biggest = std::common_type_t<StartType, SizeType>;
        return std::views::iota(static_cast<Biggest>(0), static_cast<Biggest>(size)) | std::views::transform(
            [&interpreter, start](const auto offset) -> decltype(auto) {
                return interpreter.memoryCell(start + offset);
            });
    }

    template <typename Period, std::integral StartType, std::integral SizeType = uint8_t>
    decltype(auto) getRegisterRange(Interpreter<Period>& interpreter, StartType start, SizeType size = 0xF) {
        using Biggest = std::common_type_t<decltype(start), decltype(size)>;
        return std::views::iota(static_cast<Biggest>(0), static_cast<Biggest>(size)) | std::views::transform(
            [&interpreter, start](const auto offset) -> decltype(auto) {
                return interpreter.vxRegister(static_cast<VxRegister>(start + offset));
            });
    }
}
