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
    Interpreter::Duration expected { sixtiethsOfSecond { value } };
    CAPTURE(registerIndex, value);
    interpreter.vxRegister(reg) = value;

    interpreter.execute(instruction);

    CHECK(interpreter.timer(Timer::Delay) == expected);
}

TEST_CASE("Advancing time advances also the timers") {
    const Interpreter::Duration instructionDuration { GENERATE(1ms, 2ms) };
    Interpreter interpreter { instructionDuration };
    const Interpreter::Duration startingValue {
        GENERATE_COPY(Interpreter::Duration { 1s }, Interpreter::Duration { 2s }, instructionDuration)
    };
    const auto timer = GENERATE(Timer::Delay, Timer::Sound);
    CAPTURE(instructionDuration, startingValue, timer);
    interpreter.timer(timer) = startingValue;
    std::array memoryContent { 0x60, 0x00 };
    auto memory = getMemoryRange(interpreter, MemoryMap::RomStart);
    std::ranges::copy(memoryContent, memory.begin());

    interpreter.fetchAndExecute();

    CHECK(interpreter.timer(timer) == startingValue - instructionDuration);
}

TEST_CASE("Advancing time do not decrement timers under 0") {
    Interpreter interpreter;
    const auto timer = GENERATE(Timer::Delay, Timer::Sound);
    interpreter.timer(timer) = Interpreter::Duration::zero();
    std::array memoryContent { 0x60, 0x00 };
    auto memory = getMemoryRange(interpreter, MemoryMap::RomStart);
    std::ranges::copy(memoryContent, memory.begin());

    interpreter.fetchAndExecute();

    CHECK(interpreter.timer(timer) == Interpreter::Duration::zero());
}

TEST_CASE("0xF*15 instructions read the delay timer") {
    Interpreter interpreter;
    auto registerIndex = GENERATE(0x0, 0x1, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const auto initialRegisterValue = GENERATE(0x00, 0xFF);
    const auto timerValue = GENERATE(sixtiethsOfSecond { 0 }, sixtiethsOfSecond { 1 }, sixtiethsOfSecond { 0xFF });
    const auto expectedValue = sixtiethsOfSecond { timerValue }.count();
    const uint16_t instruction = 0xF015 | registerIndex << 8;
    CAPTURE(registerIndex, initialRegisterValue, timerValue);
    interpreter.vxRegister(reg) = initialRegisterValue;
    interpreter.timer(Timer::Delay) = timerValue;

    interpreter.execute(instruction);

    CHECK(interpreter.vxRegister(reg) == expectedValue);
}

TEST_CASE("0xF*15 instructions round upwards the delay timer value") {
    Interpreter interpreter;
    constexpr Interpreter::Duration minDuration { 1 };
    const auto correction = GENERATE_COPY(minDuration, sixtiethsOfSecond { 1 } - minDuration);
    const auto timerValue = sixtiethsOfSecond { 1 } + correction;
    constexpr uint16_t instruction = 0xF015;
    CAPTURE(correction);
    interpreter.timer(Timer::Delay) = timerValue;

    interpreter.execute(instruction);

    CHECK(interpreter.vxRegister(VxRegister::V0) == 2);
}
