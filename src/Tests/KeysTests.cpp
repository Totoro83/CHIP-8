#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "catch2/generators/catch_generators_range.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("Pressing a key set that key only as pressed") {
    // Arrange
    const auto keyPressed = static_cast<Key>(GENERATE(range(0, 16)));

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
    REQUIRE_THROWS_AS(interpreter.setKey(key, true), std::out_of_range);
}

TEST_CASE("Reading an invalid key throws") {
    // Arrange
    const auto keyIndex = GENERATE(-1, 16);
    const auto key = static_cast<Key>(keyIndex);

    const Interpreter interpreter { createInterpreter() };

    // Act + Assert
    REQUIRE_THROWS_AS(interpreter.isKeySet(key), std::out_of_range);
}

TEST_CASE("Set keys can be deselected") {
    // Arrange
    const auto key = static_cast<Key>(GENERATE(range(0, 16)));
    Interpreter interpreter { createInterpreter() };

    // Act
    interpreter.setKey(key, true);
    interpreter.setKey(key, false);

    // Assert
    REQUIRE_FALSE(interpreter.isKeySet(key));
}

TEST_CASE("Key instructions tests") {
    const auto key = static_cast<Key>(GENERATE(range(0, 16)));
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
