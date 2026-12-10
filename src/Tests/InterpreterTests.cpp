#include <algorithm>
#include <numeric>
#include <ranges>
#include <vector>
#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/generators/catch_generators_range.hpp"
#include "catch2/matchers/catch_matchers.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"

import Interpreter;
import UI;

using namespace chip8;

namespace {
    decltype(auto) getMemoryRange(Interpreter& interpreter, auto start, auto size) {
        return std::views::iota(0, static_cast<int>(size)) | std::views::transform(
            [&interpreter, start](const auto offset) {
                return interpreter.memoryCell(start + offset);
            });
    }

    decltype(auto) getRegisterRange(Interpreter& interpreter, auto start, auto size) {
        return std::views::iota(0, static_cast<int>(size)) | std::views::transform(
            [&interpreter, start](const auto offset) {
                return interpreter.vxRegister(static_cast<VxRegister>(start + offset));
            });
    }
}

TEST_CASE("Registers Vx can be independently read and written") {
    const uint8_t value1 = GENERATE(1, 2);
    const uint8_t value2 = 2 - value1;
    const auto registerIndex1 = GENERATE(range(0, 15));
    const auto register1 { static_cast<VxRegister>(registerIndex1) };
    const auto register2 { static_cast<VxRegister>(GENERATE_COPY(range(registerIndex1 + 1, 16))) };
    Interpreter interpreter;
    CAPTURE(value1, registerIndex1);

    interpreter.vxRegister(register1) = value1;
    interpreter.vxRegister(register2) = value2;

    REQUIRE(interpreter.vxRegister(register1) == value1);
    REQUIRE(interpreter.vxRegister(register2) == value2);
    REQUIRE(static_cast<const Interpreter>(interpreter).vxRegister(register1) == value1);
    REQUIRE(static_cast<const Interpreter>(interpreter).vxRegister(register2) == value2);
}

TEST_CASE("Register I can contain 12 bits wide values") {
    Interpreter interpreter;
    const uint16_t value = GENERATE(0, 0xFFF);

    interpreter.iRegister() = value;

    REQUIRE(interpreter.iRegister() == value);
    REQUIRE(static_cast<const Interpreter>(interpreter).iRegister() == value);
}

TEST_CASE("It is possible to store data in the main memory") {
    Interpreter interpreter;
    const uint8_t value1 = GENERATE(0x00, 0x01, 0xFF);
    const uint8_t value2 = GENERATE(0x00, 0x01, 0xFF);
    const uint16_t address1 = GENERATE(0x00, 0xFFF);
    const uint16_t address2 = GENERATE(0x01, 0xFFE);
    CAPTURE(value1, value2, address1, address2);

    interpreter.memoryCell(address1) = value1;
    interpreter.memoryCell(address2) = value2;

    REQUIRE(interpreter.memoryCell(address1) == value1);
    REQUIRE(interpreter.memoryCell(address2) == value2);
}

TEST_CASE("If a not existing memory location is accessed, an exception is thrown") {
    Interpreter interpreter;
    constexpr uint16_t address = 0x1000;

    REQUIRE_THROWS_AS(interpreter.memoryCell(address), std::out_of_range);
}

TEST_CASE("It is possible to load a rom using ranges") {
    Interpreter interpreter;
    const uint16_t dataSize = GENERATE(0xF, 0xFF, 0x800);
    const uint8_t startingValue = GENERATE(0x00, 0x0F);
    const uint16_t unclampedEndingValue = startingValue + dataSize;
    const auto data =
        std::views::iota(static_cast<uint16_t>(startingValue), unclampedEndingValue) |
        std::views::transform([](const uint16_t value) {
            return static_cast<uint8_t>(value);
        }) |
        std::ranges::to<std::vector<uint8_t>>();

    std::ranges::copy(data, interpreter.getDataRange().begin());

    CHECK_THAT(data, Catch::Matchers::RangeEquals(interpreter.getDataRange() | std::views::take(data.size())));
    REQUIRE(interpreter.memoryCell(0x200) == startingValue);
}

TEST_CASE("Constant instruction tests") {
    Interpreter interpreter;
    const uint8_t initialValue = GENERATE(0x00, 0x10);
    const auto registerIndex = GENERATE(range(0, 15));
    const auto reg = static_cast<VxRegister>(registerIndex);
    CAPTURE(initialValue, registerIndex);

    interpreter.vxRegister(reg) = initialValue;

    SECTION("0x6*** instructions set the value chosen on the right register") {
        const uint8_t value = GENERATE(0x00, 0xFF);
        const uint16_t instruction = 0x6000 | (registerIndex << 8) | value;
        CAPTURE(value);

        interpreter.execute(instruction);

        REQUIRE(interpreter.vxRegister(reg) == value);
    }

    SECTION("0x7*** instructions add the value chosen to the register") {
        const uint8_t increment = GENERATE(0x10, 0x20);
        const uint16_t instruction = 0x7000 | (registerIndex << 8) | increment;
        const uint8_t expectedValue = initialValue + increment;
        CAPTURE(increment);

        interpreter.execute(instruction);

        REQUIRE(interpreter.vxRegister(reg) == expectedValue);
    }
}

TEST_CASE("0x8**0 instructions assign the value of one register to another") {
    Interpreter interpreter;
    const auto register1Index = GENERATE(0, 15);
    const auto register2Index = GENERATE(1, 2);
    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const uint8_t initialValue = GENERATE(0x00, 0x10);
    const uint8_t targetValue = GENERATE(0x00, 0x20);
    const uint16_t instruction = 0x8000 | (register1Index << 8) | (register2Index << 4);
    CAPTURE(register1Index, register2Index, initialValue, targetValue);
    interpreter.vxRegister(register1) = initialValue;
    interpreter.vxRegister(register2) = targetValue;

    interpreter.execute(instruction);

    REQUIRE(interpreter.vxRegister(register1) == targetValue);
}

TEST_CASE("Bitwise instruction tests") {
    Interpreter interpreter;
    const auto register1Index = GENERATE(0, 15);
    const auto register2Index = GENERATE(1, 2);
    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const uint8_t value1 = GENERATE(0x00, 0xFF);
    const uint8_t value2 = GENERATE(0x00, 0xFF);
    CAPTURE(register1Index, register2Index, value1, value2);

    interpreter.vxRegister(register1) = value1;
    interpreter.vxRegister(register2) = value2;

    SECTION("0x8**1 instructions calculate the bitwise-or result of two registers") {
        const uint16_t instruction = 0x8001 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 | value2;

        interpreter.execute(instruction);

        REQUIRE(interpreter.vxRegister(register1) == expectedValue);
    }

    SECTION("0x8**2 instructions calculate the bitwise-and result of two registers") {
        const uint16_t instruction = 0x8002 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 & value2;

        interpreter.execute(instruction);

        REQUIRE(interpreter.vxRegister(register1) == expectedValue);
    }

    SECTION("0x8**3 instructions calculate the bitwise-xor result of two registers") {
        const uint16_t instruction = 0x8003 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 ^ value2;

        interpreter.execute(instruction);

        REQUIRE(interpreter.vxRegister(register1) == expectedValue);
    }
}

TEST_CASE("Arithmetic instruction tests") {
    Interpreter interpreter;
    const auto register1Index = GENERATE(0, 14, 15);
    const auto register2Index = GENERATE(1, 2);
    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const uint8_t value1 = GENERATE(0x00, 0x10, 0xFF);
    const uint8_t value2 = GENERATE(0x00, 0x10, 0xFF);
    interpreter.vxRegister(register1) = value1;
    interpreter.vxRegister(register2) = value2;
    CAPTURE(register1Index, register2Index, value1, value2);

    SECTION("0x8**4 instructions calculate the sum of two registers with carry") {
        const uint16_t instruction = 0x8004 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 + value2;
        const uint8_t expectedCarry = value1 + value2 > 0xFF ? 1 : 0;

        interpreter.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(interpreter.vxRegister(register1) == expectedValue);
        }
        REQUIRE(interpreter.vxRegister(VxRegister::VF) == expectedCarry);
    }

    SECTION("0x8**5 instructions calculate the difference between two registers with borrow") {
        const uint16_t instruction = 0x8005 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 - value2;
        const uint8_t expectedBorrow = value1 < value2 ? 1 : 0;

        interpreter.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(interpreter.vxRegister(register1) == expectedValue);
        }
        REQUIRE(interpreter.vxRegister(VxRegister::VF) == expectedBorrow);
    }

    SECTION("0x8**6 instructions right-shifts one register value while saving the discarded bit") {
        const uint16_t instruction = 0x8006 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value2 >> 1;
        const uint8_t discardedBit = value2 & 0x01;

        interpreter.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(interpreter.vxRegister(register1) == expectedValue);
        }
        REQUIRE(interpreter.vxRegister(register2) == value2);
        REQUIRE(interpreter.vxRegister(VxRegister::VF) == discardedBit);
    }

    SECTION("0x8**7 instructions calculate the difference between two registers inverting the registers") {
        const uint16_t instruction = 0x8007 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value2 - value1;
        const uint8_t expectedBorrow = value2 < value1 ? 1 : 0;

        interpreter.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(interpreter.vxRegister(register1) == expectedValue);
        }
        REQUIRE(interpreter.vxRegister(VxRegister::VF) == expectedBorrow);
    }

    SECTION("0x8**E instructions left-shifts one register value while saving the discarded bit") {
        const uint16_t instruction = 0x800E | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value2 << 1;
        const uint8_t discardedBit = value2 & 0x80 ? 1 : 0;

        interpreter.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(interpreter.vxRegister(register1) == expectedValue);
        }
        REQUIRE(interpreter.vxRegister(register2) == value2);
        REQUIRE(interpreter.vxRegister(VxRegister::VF) == discardedBit);
    }
}

TEST_CASE("0xA*** instructions load an address in the I register") {
    Interpreter interpreter;
    const uint16_t initialAddress = GENERATE(0x00F, 0x0FF);
    const uint16_t address = GENERATE(0x000, 0xFFF);
    const uint16_t instruction = 0xA000 | address;
    CAPTURE(initialAddress, address);
    interpreter.iRegister() = initialAddress;

    interpreter.execute(instruction);

    REQUIRE(interpreter.iRegister() == address);
}

TEST_CASE("0xF*1E instructions increment the I register by the amount of a Vx register") {
    Interpreter interpreter;
    const uint16_t initialAddress = GENERATE(0x00F, 0x0FF);
    const uint8_t increment = GENERATE(0x00, 0xFF);
    const uint8_t registerIndex = GENERATE(0x0, 0xF);
    const auto reg = static_cast<VxRegister>(registerIndex);
    const uint16_t instruction = 0xF01E | registerIndex << 8;
    const uint16_t expectedAddress = initialAddress + increment;
    CAPTURE(initialAddress, increment);
    interpreter.iRegister() = initialAddress;
    interpreter.vxRegister(reg) = increment;

    interpreter.execute(instruction);

    REQUIRE(interpreter.iRegister() == expectedAddress);
}

TEST_CASE("0xF*29 instructions load the address of a digit sprite") {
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

    Interpreter interpreter;
    const auto digit = GENERATE_COPY(range(0, static_cast<int>(digits.size())));
    auto expectedSequence = digits[digit];
    const uint8_t startingAddress = GENERATE(0x00, 0x0F);
    const uint8_t digitRegisterIndex = GENERATE(0x0, 0xF);
    const auto digitRegister = static_cast<VxRegister>(digitRegisterIndex);
    const uint16_t instruction = 0xF029 | digitRegisterIndex << 8;
    CAPTURE(digit, startingAddress, digitRegisterIndex);
    interpreter.iRegister() = startingAddress;
    interpreter.vxRegister(digitRegister) = digit;

    interpreter.execute(instruction);

    auto memory = getMemoryRange(interpreter, interpreter.iRegister(), expectedSequence.size());
    CHECK_THAT(memory, Catch::Matchers::RangeEquals(expectedSequence));
}

TEST_CASE("0xF*33 instructions store the hexadecimal digits of a register in memory") {
    Interpreter interpreter;
    const uint16_t address = GENERATE(0x200, 0x800, 0xFFD);
    const uint8_t digitRegisterIndex = GENERATE(0x0, 0xF);
    const uint8_t value = GENERATE(0x0, 0xF, 0x10, 0xFF);
    const auto digitRegister = static_cast<VxRegister>(digitRegisterIndex);
    const uint16_t instruction = 0xF033 | digitRegisterIndex << 8;
    CAPTURE(address, digitRegisterIndex);
    interpreter.vxRegister(digitRegister) = value;
    interpreter.iRegister() = address;

    interpreter.execute(instruction);

    const std::vector expectedSequence = { (value / 100), (value / 10 % 10), (value % 10) };
    auto memory = getMemoryRange(interpreter, interpreter.iRegister(), expectedSequence.size());
    CHECK_THAT(memory, Catch::Matchers::RangeEquals(expectedSequence));
}

TEST_CASE("0xF*33 instructions run even if not enough memory is available") {
    Interpreter interpreter;
    const uint16_t address = GENERATE(0xFFE, 0xFFF);
    interpreter.iRegister() = address;
    constexpr uint16_t instruction = 0xF033 | 0x0F << 8;
    CAPTURE(address);

    REQUIRE_NOTHROW(interpreter.execute(instruction));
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

        interpreter.execute(instruction);

        auto memory = getMemoryRange(interpreter, initialAddress, elementCount);
        CHECK_THAT(memory, Catch::Matchers::RangeEquals(expectedSequence));
        REQUIRE(interpreter.iRegister() == initialAddress + elementCount);
    }

    SECTION("0xF*65 instructions store pointed memory to Vx registers") {
        const uint16_t instruction = 0xF065 | lastRegisterIndex << 8;
        for (const auto [offset, value] : enumerate(expectedSequence)) {
            interpreter.memoryCell(initialAddress + offset) = value;
        }

        interpreter.execute(instruction);

        auto registers = getRegisterRange(interpreter, 0, elementCount);
        CHECK_THAT(registers, Catch::Matchers::RangeEquals(expectedSequence));
        REQUIRE(interpreter.iRegister() == initialAddress + elementCount);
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
