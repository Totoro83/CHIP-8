#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include <ranges>
import Interpreter;

import InterpreterTestUtilities;

using namespace chip8;
using namespace std::literals;

TEST_CASE("0xF*15 instructions set the delay timer") {
    // Arrange
    const uint8_t registerIndex = GENERATE(0x0, 0x1, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const uint16_t instruction = 0xF007 | registerIndex << 8;
    const uint8_t value = GENERATE(0x00, 0x01, 0xFF);
    Interpreter::Duration expected { sixtiethsOfSecond { value } };
    CAPTURE(registerIndex, value);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(reg) = value;

    // Act
    auto additionalEffect = interpreter.execute(instruction);

    // Assert
    CHECK(interpreter.timer(Timer::Delay) == expected);
    CHECK(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("Advancing time advances also the timers") {
    // Arrange
    const Interpreter::Duration instructionDuration { GENERATE(1ms, 2ms) };
    const Interpreter::Duration startingValue {
        GENERATE_COPY(Interpreter::Duration { 1s }, Interpreter::Duration { 2s }, instructionDuration)
    };
    const auto timer = GENERATE(Timer::Delay, Timer::Sound);
    CAPTURE(instructionDuration, startingValue, timer);

    Interpreter interpreter { createInterpreter(instructionDuration) };
    interpreter.timer(timer) = startingValue;
    loadRom(interpreter, std::array { 0x6000 });

    // Act
    interpreter.fetchAndExecute();

    // Assert
    CHECK(interpreter.timer(timer) == startingValue - instructionDuration);
}

TEST_CASE("Advancing time do not decrement timers under 0") {
    // Arrange
    const auto timer = GENERATE(Timer::Delay, Timer::Sound);

    Interpreter interpreter { createInterpreter() };
    interpreter.timer(timer) = Interpreter::Duration::zero();
    loadRom(interpreter, std::array { 0x6000 });

    // Act
    interpreter.fetchAndExecute();

    // Assert
    CHECK(interpreter.timer(timer) == Interpreter::Duration::zero());
}

TEST_CASE("0xF*15 instructions read the delay timer") {
    // Arrange
    auto registerIndex = GENERATE(0x0, 0x1, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const auto initialRegisterValue = GENERATE(0x00, 0xFF);
    const auto timerValue = GENERATE(0, 1, 0xFF);
    const uint16_t instruction = 0xF015 | registerIndex << 8;
    CAPTURE(registerIndex, initialRegisterValue, timerValue);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(reg) = initialRegisterValue;
    interpreter.timer(Timer::Delay) = sixtiethsOfSecond { timerValue };

    // Act
    interpreter.execute(instruction);

    // Assert
    CHECK(interpreter.vxRegister(reg) == timerValue);
}

TEST_CASE("0xF*15 instructions round upwards the delay timer value") {
    // Arrange
    constexpr Interpreter::Duration minDuration { 1 };
    const auto correction = GENERATE_COPY(minDuration, sixtiethsOfSecond { 1 } - minDuration);
    const auto timerValue = sixtiethsOfSecond { 1 } + correction;
    constexpr uint16_t instruction = 0xF015;
    CAPTURE(correction);

    Interpreter interpreter { createInterpreter() };
    interpreter.timer(Timer::Delay) = timerValue;

    // Act
    interpreter.execute(instruction);

    // Assert
    CHECK(interpreter.vxRegister(VxRegister::V0) == 2);
}
