module;
#include <ranges>
export module InterpreterTestUtilities;
import Interpreter;

export namespace chip8 {
    decltype(auto) getMemoryRange(Interpreter& interpreter, auto start, auto size) {
        return std::views::iota(0, static_cast<int>(size)) | std::views::transform(
            [&interpreter, start](const auto offset) {
                return interpreter.memoryCell(start + offset);
            });
    }

    decltype(auto) getRegisterRange(Interpreter& interpreter, auto start, auto size) {
        return std::views::iota(0, static_cast<int>(size)) | std::views::transform(
            [&interpreter, start](const auto offset) {
                return interpreter.vxRegister(static_cast<VxRegister>(start + offset));
            });
    }
}
