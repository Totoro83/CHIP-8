#include <ranges>
#include <vector>
#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/generators/catch_generators_range.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("0xF*29 instructions load the address of a digit sprite") {
    // Arrange
    using namespace std::views;

    const std::vector<std::vector<uint8_t>> digits = {
        { 0xF0, 0x90, 0x90, 0x90, 0xF0 },
        { 0x20, 0x60, 0x20, 0x20, 0x70 },
        { 0xF0, 0x10, 0xF0, 0x80, 0xF0 },
        { 0xF0, 0x10, 0xF0, 0x10, 0xF0 },
        { 0x90, 0x90, 0xF0, 0x10, 0x10 },
        { 0xF0, 0x80, 0xF0, 0x10, 0xF0 },
        { 0xF0, 0x80, 0xF0, 0x90, 0xF0 },
        { 0xF0, 0x10, 0x20, 0x40, 0x40 },
        { 0xF0, 0x90, 0xF0, 0x90, 0xF0 },
        { 0xF0, 0x90, 0xF0, 0x10, 0xF0 },
        { 0xF0, 0x90, 0xF0, 0x90, 0x90 },
        { 0xE0, 0x90, 0xE0, 0x90, 0xE0 },
        { 0xF0, 0x80, 0x80, 0x80, 0xF0 },
        { 0xE0, 0x90, 0x90, 0x90, 0xE0 },
        { 0xF0, 0x80, 0xF0, 0x80, 0xF0 },
        { 0xF0, 0x80, 0xF0, 0x80, 0x80 },
    };

    const auto digit = GENERATE_COPY(range(0, static_cast<int>(digits.size())));
    auto expectedSequence = digits[digit];
    const uint8_t startingAddress = GENERATE(0x00, 0x0F);
    const uint8_t digitRegisterIndex = GENERATE(0x0, 0xF);
    const auto digitRegister = static_cast<VxRegister>(digitRegisterIndex);
    const uint16_t instruction = 0xF029 | digitRegisterIndex << 8;
    CAPTURE(digit, startingAddress, digitRegisterIndex);

    Interpreter interpreter { createInterpreter() };
    interpreter.iRegister() = startingAddress;
    interpreter.vxRegister(digitRegister) = digit;

    // Act
    auto additionalEffect = interpreter.execute(instruction);

    // Assert
    auto memory = getMemoryRange(interpreter, interpreter.iRegister(), expectedSequence.size());
    CHECK_THAT(memory, Catch::Matchers::RangeEquals(expectedSequence));
    REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("0xF*33 instructions store the hexadecimal digits of a register in memory") {
    // Arrange
    const uint16_t address = GENERATE(0x200, 0x800, 0xFFD);
    const uint8_t digitRegisterIndex = GENERATE(0x0, 0xF);
    const uint8_t value = GENERATE(0x0, 0xF, 0x10, 0xFF);
    const auto digitRegister = static_cast<VxRegister>(digitRegisterIndex);
    const uint16_t instruction = 0xF033 | digitRegisterIndex << 8;
    CAPTURE(address, digitRegisterIndex);

    Interpreter interpreter { createInterpreter() };
    interpreter.vxRegister(digitRegister) = value;
    interpreter.iRegister() = address;

    // Act
    auto additionalEffect = interpreter.execute(instruction);

    // Assert
    const std::vector expectedSequence = { (value / 100), (value / 10 % 10), (value % 10) };
    auto memory = getMemoryRange(interpreter, interpreter.iRegister(), expectedSequence.size());
    CHECK_THAT(memory, Catch::Matchers::RangeEquals(expectedSequence));
    REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("0xF*33 instructions run even if not enough memory is available") {
    // Arrange
    const uint16_t address = GENERATE(0xFFE, 0xFFF);
    CAPTURE(address);

    Interpreter interpreter { createInterpreter() };
    interpreter.iRegister() = address;
    constexpr uint16_t instruction = 0xF033 | 0x0F << 8;

    // Act + Assert
    REQUIRE_NOTHROW(interpreter.execute(instruction));
}
