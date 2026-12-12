#include <ranges>
#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("0xA*** instructions load an address in the I register") {
    Interpreter interpreter;
    const uint16_t initialAddress = GENERATE(0x00F, 0x0FF);
    const uint16_t address = GENERATE(0x000, 0xFFF);
    const uint16_t instruction = 0xA000 | address;
    CAPTURE(initialAddress, address);
    interpreter.iRegister() = initialAddress;

    auto additionalEffect = interpreter.execute(instruction);

    REQUIRE(interpreter.iRegister() == address);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("0xF*1E instructions increment the I register by the amount of a Vx register") {
    Interpreter interpreter;
    const uint16_t initialAddress = GENERATE(0x00F, 0x0FF);
    const uint8_t increment = GENERATE(0x00, 0xFF);
    const uint8_t registerIndex = GENERATE(0x0, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const uint16_t instruction = 0xF01E | registerIndex << 8;
    const uint16_t expectedAddress = initialAddress + increment;
    CAPTURE(initialAddress, increment, registerIndex);
    interpreter.iRegister() = initialAddress;
    interpreter.vxRegister(reg) = increment;

    auto additionalEffect = interpreter.execute(instruction);

    REQUIRE(interpreter.iRegister() == expectedAddress);
    REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("Memory read and write instruction tests") {
    using namespace std::views;
    Interpreter interpreter;
    const uint16_t initialAddress = GENERATE(0x200, 0x800);
    const auto lastRegisterIndex = GENERATE(0x00, 0x02, 0x0F);
    const auto startingValue = GENERATE(0x0F, 0x3F);
    const auto elementCount = lastRegisterIndex + 1;
    const auto expectedSequence = iota(startingValue) | take(elementCount);
    CAPTURE(initialAddress, lastRegisterIndex, startingValue);

    interpreter.iRegister() = initialAddress;

    SECTION("0xF*55 instructions store Vx registers to pointed memory") {
        const uint16_t instruction = 0xF055 | lastRegisterIndex << 8;
        for (const auto [regIndex, value] : enumerate(expectedSequence)) {
            interpreter.vxRegister(static_cast<VxRegister>(regIndex)) = value;
        }

        auto additionalEffect = interpreter.execute(instruction);

        auto memory = getMemoryRange(interpreter, initialAddress, elementCount);
        CHECK_THAT(memory, Catch::Matchers::RangeEquals(expectedSequence));
        REQUIRE(interpreter.iRegister() == initialAddress + elementCount);
        REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
    }

    SECTION("0xF*65 instructions store pointed memory to Vx registers") {
        const uint16_t instruction = 0xF065 | lastRegisterIndex << 8;
        for (const auto [offset, value] : enumerate(expectedSequence)) {
            interpreter.memoryCell(initialAddress + offset) = value;
        }

        auto additionalEffect = interpreter.execute(instruction);

        auto registers = getRegisterRange(interpreter, 0, elementCount);
        CHECK_THAT(registers, Catch::Matchers::RangeEquals(expectedSequence));
        REQUIRE(interpreter.iRegister() == initialAddress + elementCount);
        REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
    }
}

TEST_CASE("Memory read and write out of bound tests") {
    Interpreter interpreter;
    interpreter.iRegister() = 0xFFF;

    SECTION("0xF*55 instructions run even if not enough memory is available") {
        constexpr uint16_t instruction = 0xF055 | 0x0F << 8;

        REQUIRE_NOTHROW(interpreter.execute(instruction));
    }

    SECTION("0xF*65 instructions run even if not enough memory is available") {
        constexpr uint16_t instruction = 0xF065 | 0x0F << 8;

        REQUIRE_NOTHROW(interpreter.execute(instruction));
    }
}
