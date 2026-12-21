#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include <ranges>
import Interpreter;

import InterpreterTestUtilities;

using namespace chip8;
using namespace std::literals;

TEST_CASE("0xF*15 instructions set the delay timer") {
    Interpreter interpreter;
    const uint8_t registerIndex = GENERATE(0x0, 0x1, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const uint16_t instruction = 0xF007 | registerIndex << 8;
    const uint8_t value = GENERATE(0x00, 0x01, 0xFF);
    using sixtiethsOfSecond = std::chrono::duration<uintmax_t, std::ratio<1, 60>>;
    Interpreter::Duration expected { sixtiethsOfSecond { value } };
    CAPTURE(registerIndex, value);
    interpreter.vxRegister(reg) = value;

    interpreter.execute(instruction);

    CHECK(interpreter.timer(Timer::Delay) == expected);
}

TEST_CASE("Advancing time advances also timers") {
    const Interpreter::Duration instructionDuration { GENERATE(1ms, 2ms) };
    Interpreter interpreter { instructionDuration };
    const Interpreter::Duration startingValue {
        GENERATE_COPY(Interpreter::Duration { 1s }, Interpreter::Duration { 2s }, instructionDuration)
    };
    CAPTURE(instructionDuration, startingValue);
    interpreter.timer(Timer::Delay) = startingValue;
    std::array memoryContent { 0x60, 0x00 };
    auto memory = getMemoryRange(interpreter, MemoryMap::RomStart);
    std::ranges::copy(memoryContent, memory.begin());

    interpreter.fetchAndExecute();

    CHECK(interpreter.timer(Timer::Delay) == startingValue - instructionDuration);
}

TEST_CASE("Advancing time do not decrement timers under 0") {
    Interpreter interpreter;
    interpreter.timer(Timer::Delay) = Interpreter::Duration::zero();
    std::array memoryContent { 0x60, 0x00 };
    auto memory = getMemoryRange(interpreter, MemoryMap::RomStart);
    std::ranges::copy(memoryContent, memory.begin());

    interpreter.fetchAndExecute();

    CHECK(interpreter.timer(Timer::Delay) == Interpreter::Duration::zero());
}
