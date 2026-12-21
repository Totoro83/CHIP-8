#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include <ranges>
import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;
using namespace std::literals;

TEST_CASE("Advancing time tests") {
    const auto instructionDuration = GENERATE(1ms, 2ms);
    const auto halfInstructionDuration = static_cast<Interpreter<>::TimeInterval>(instructionDuration) / 2;
    Interpreter<> interpreter(instructionDuration);
    std::array memoryContent { 0x60, 0x01, 0x60, 0x02, 0x60, 0x03 };
    auto memory = getMemoryRange(interpreter, MemoryMap::RomStart);
    std::ranges::copy(memoryContent, memory.begin());
    CAPTURE(instructionDuration);

    SECTION("Advancing emulation by time executes instructions") {
        const auto instructionsToExecute = GENERATE(0, 1, 2, 3);
        CAPTURE(instructionsToExecute);

        interpreter.advance(instructionDuration * instructionsToExecute);

        REQUIRE(interpreter.vxRegister(VxRegister::V0) == instructionsToExecute);
    }

    SECTION("Advancing emulation time by less than an instruction does not execute that instruction") {
        interpreter.advance(instructionDuration);
        interpreter.advance(halfInstructionDuration);

        REQUIRE(interpreter.vxRegister(VxRegister::V0) == 0x01);
    }

    SECTION("Advancing emulation time multiple times keep non-consumed time into account") {
        interpreter.advance(instructionDuration + halfInstructionDuration);
        interpreter.advance(halfInstructionDuration);

        REQUIRE(interpreter.vxRegister(VxRegister::V0) == 0x02);
    }
}
