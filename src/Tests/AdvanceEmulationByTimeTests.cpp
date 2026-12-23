#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include <ranges>
import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;
using namespace std::literals;

TEST_CASE("Advancing time tests") {
    const auto halfInstructionDuration = GENERATE(500us, 1ms);
    const auto instructionDuration = halfInstructionDuration * 2;
    CAPTURE(halfInstructionDuration);

    Interpreter interpreter { createInterpreter(instructionDuration) };
    loadRom(interpreter, std::array { 0x6001, 0x6002, 0x6003 });

    SECTION("Advancing emulation by time executes instructions") {
        // Arrange
        const auto instructionsToExecute = GENERATE(0, 1, 2, 3);
        CAPTURE(instructionsToExecute);

        // Act
        interpreter.simulateFor(instructionDuration * instructionsToExecute);

        // Assert
        REQUIRE(interpreter.vxRegister(VxRegister::V0) == instructionsToExecute);
    }

    SECTION("Advancing emulation time by less than an instruction does not execute that instruction") {
        // Act
        interpreter.simulateFor(instructionDuration);
        interpreter.simulateFor(halfInstructionDuration);

        // Assert
        REQUIRE(interpreter.vxRegister(VxRegister::V0) == 0x01);
    }

    SECTION("Advancing emulation time multiple times keep non-consumed time into account") {
        // Act
        interpreter.simulateFor(instructionDuration + halfInstructionDuration);
        interpreter.simulateFor(halfInstructionDuration);

        // Assert
        REQUIRE(interpreter.vxRegister(VxRegister::V0) == 0x02);
    }
}
