#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "catch2/generators/catch_generators_range.hpp"
#include <ranges>

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("Pressing a key set that key only as pressed") {
    // Arrange
    const auto keyPressed = static_cast<Key>(GENERATE(range(0x0, 0x10)));

    Interpreter interpreter { createInterpreter() };

    // Act
    interpreter.setKey(keyPressed, true);

    // Assert
    for (auto keyIndex = 0; keyIndex < 16; ++keyIndex) {
        const auto key = static_cast<Key>(keyIndex);
        const auto isPressed = key == keyPressed;
        CHECK(interpreter.isKeySet(key) == isPressed);
    }
}

TEST_CASE("Setting an invalid key throws") {
    // Arrange
    const auto keyIndex = GENERATE(-1, 16);
    const auto key = static_cast<Key>(keyIndex);

    Interpreter interpreter { createInterpreter() };

    // Act + Assert
    CHECK_THROWS_AS(interpreter.setKey(key, true), std::out_of_range);
}

TEST_CASE("Reading an invalid key throws") {
    // Arrange
    const auto keyIndex = GENERATE(-1, 16);
    const auto key = static_cast<Key>(keyIndex);

    const Interpreter interpreter { createInterpreter() };

    // Act + Assert
    CHECK_THROWS_AS(interpreter.isKeySet(key), std::out_of_range);
}

TEST_CASE("Set keys can be deselected") {
    // Arrange
    const auto key = static_cast<Key>(GENERATE(range(0x0, 0x10)));
    Interpreter interpreter { createInterpreter() };

    // Act
    interpreter.setKey(key, true);
    interpreter.setKey(key, false);

    // Assert
    CHECK_FALSE(interpreter.isKeySet(key));
}

TEST_CASE("Key instructions tests") {
    const auto key = static_cast<Key>(GENERATE(range(0x0, 0x10)));
    const auto registerValue = GENERATE(0x0, 0x1, 0xF);
    const auto registerIndex = GENERATE(0x0, 0x1, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    CAPTURE(key, registerValue, registerIndex);

    Interpreter interpreter { createInterpreter() };
    interpreter.setKey(key, true);
    interpreter.vxRegister(reg) = registerValue;

    SECTION("0xE*9E instructions skip when a key is pressed") {
        // Arrange
        const auto instruction = 0xE09E | registerIndex << 8;

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        auto expectedEffect = static_cast<uint8_t>(key) == registerValue
                                  ? AdditionalInstructionEffect::SkipNextInstruction
                                  : AdditionalInstructionEffect::None;
        CHECK(additionalEffect == expectedEffect);
    }

    SECTION("0xE*A1 instructions skip when a key is not pressed") {
        // Arrange
        const auto instruction = 0xE0A1 | registerIndex << 8;

        // Act
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        auto expectedEffect = static_cast<uint8_t>(key) == registerValue
                                  ? AdditionalInstructionEffect::None
                                  : AdditionalInstructionEffect::SkipNextInstruction;
        CHECK(additionalEffect == expectedEffect);
    }
}

TEST_CASE("0xF*0A instructions wait when called until a key is pressed") {
    Interpreter interpreter { createInterpreter() };

    SECTION("Not pressing any button don't stop waiting") {
        // Act
        auto additionalEffect = interpreter.execute(0xF00A);

        // Assert
        CHECK(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
    }

    SECTION("Pressing a button but not releasing don't stop waiting") {
        // Arrange
        interpreter.execute(0xF00A);

        // Act
        interpreter.setKey(Key::A, true);
        auto additionalEffect = interpreter.execute(0xF00A);

        // Assert
        CHECK(additionalEffect == AdditionalInstructionEffect::DontIncrementProgramCounter);
    }

    SECTION("Pressing and releasing a button returns the button pressed") {
        // Arrange
        auto keyIndex = GENERATE(range(0x0, 0x10));
        auto registerIndex = GENERATE(0x0, 0x1, 0xF);
        auto initialValue = GENERATE(0x0, 0xF);
        CAPTURE(keyIndex, registerIndex, initialValue);

        auto key = static_cast<Key>(keyIndex);
        auto reg = static_cast<VxRegister>(registerIndex);
        auto instruction = 0xF00A | registerIndex << 8;

        interpreter.vxRegister(reg) = initialValue;

        // Act
        interpreter.execute(instruction);
        interpreter.setKey(key, true);
        interpreter.execute(instruction);
        interpreter.setKey(key, false);
        auto additionalEffect = interpreter.execute(instruction);

        // Assert
        CHECK(interpreter.vxRegister(reg) == keyIndex);
        CHECK(additionalEffect == AdditionalInstructionEffect::None);
    }
}
