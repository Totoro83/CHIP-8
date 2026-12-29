#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include <array>
#include <ranges>

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;
using namespace std::literals;

TEST_CASE("Initially there is no sound playing") {
    // Arrange
    Interpreter interpreter { createInterpreter() };

    // Assert
    CHECK(interpreter.isPlayingSound() == false);
    CHECK(interpreter.timer(Timer::Sound) == Interpreter::Duration::zero());
}

TEST_CASE("0xF*18 instructions play sound") {
    // Arrange
    const uint8_t registerIndex = GENERATE(0x0, 0x1, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const uint16_t instruction = 0xF018 | registerIndex << 8;
    const uint8_t value = GENERATE(0x02, 0xFF);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(reg) = value;
    CAPTURE(registerIndex, value);

    // Act
    auto additionalEffect = interpreter.execute(instruction);

    // Assert
    CHECK(interpreter.isPlayingSound() == true);
    CHECK(interpreter.timer(Timer::Sound) == sixtiethsOfSecond { value });
    CHECK(interpreter.timer(Timer::Delay) == Interpreter::Duration::zero());
    CHECK(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("The audio stops when the audio timer reaches 0 but not before") {
    sixtiethsOfSecond instructionDuration { 1 };

    Interpreter interpreter { createInterpreter(instructionDuration) };
    loadRom(interpreter, std::array {
                0x6002, // Loads 0x02 in V0
                0xF018, // Plays a sound for V0/60 seconds
                0x1204, // Continuously jumps to the instruction 0x204, this very instruction
            });

    interpreter.fetchAndExecute();
    do {
        interpreter.fetchAndExecute();
    } while (interpreter.timer(Timer::Sound) > instructionDuration);

    SECTION("The audio is played until the end") {
        // Assert
        CHECK(interpreter.timer(Timer::Sound) > Interpreter::Duration::zero());
        CHECK(interpreter.isPlayingSound() == true);
    }

    SECTION("The audio stops when the audio timer reaches 0") {
        // Act
        interpreter.fetchAndExecute();

        // Assert
        CHECK(interpreter.timer(Timer::Sound) == Interpreter::Duration::zero());
        CHECK(interpreter.isPlayingSound() == false);
    }
}

TEST_CASE("The audio does not start if the timer is set less than 2/60 seconds") {
    // Arrange
    const auto value = GENERATE(0x01, 0x02);
    CAPTURE(value);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(VxRegister::V0) = value;

    // Act
    interpreter.execute(0xF018);

    // Assert
    const auto expected = value >= 0x02;
    CHECK(interpreter.isPlayingSound() == expected);
}
