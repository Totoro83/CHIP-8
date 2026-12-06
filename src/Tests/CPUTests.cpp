#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/generators/catch_generators_range.hpp"

import Emulator;
import UI;

TEST_CASE("Registers Vx can be independently read and written") {
    const uint8_t value1 = GENERATE(1, 2);
    const uint8_t value2 = 2 - value1;
    const uint8_t registerIndex1 = GENERATE(range(0, 15));
    const auto register1 { static_cast<VxRegister>(registerIndex1) };
    const auto register2 { static_cast<VxRegister>(GENERATE_COPY(range(registerIndex1 + 1, 16))) };
    CPU cpu;
    CAPTURE(value1, registerIndex1);

    cpu.vxRegister(register1) = value1;
    cpu.vxRegister(register2) = value2;

    REQUIRE(cpu.vxRegister(register1) == value1);
    REQUIRE(cpu.vxRegister(register2) == value2);
    REQUIRE(static_cast<const CPU>(cpu).vxRegister(register1) == value1);
    REQUIRE(static_cast<const CPU>(cpu).vxRegister(register2) == value2);
}

TEST_CASE("Register I can contain 12 bits wide values") {
    CPU cpu;
    const uint16_t value = GENERATE(0, 0xFFF);

    cpu.iRegister() = value;

    REQUIRE(cpu.iRegister() == value);
    REQUIRE(static_cast<const CPU>(cpu).iRegister() == value);
}

TEST_CASE("Constant instruction tests") {
    CPU cpu;
    const uint8_t initialValue = GENERATE(0x00, 0x10);
    const uint8_t registerIndex = GENERATE(range(0, 15));
    const auto reg = static_cast<VxRegister>(registerIndex);
    CAPTURE(initialValue, registerIndex);

    cpu.vxRegister(reg) = initialValue;

    SECTION("0x6*** instructions set the value chosen on the right register") {
        const uint8_t value = GENERATE(0x00, 0xFF);
        const uint16_t instruction = 0x6000 | (registerIndex << 8) | value;
        CAPTURE(value);

        cpu.execute(instruction);

        REQUIRE(cpu.vxRegister(reg) == value);
    }

    SECTION("0x7*** instructions add the value chosen to the register") {
        const uint8_t increment = GENERATE(0x10, 0x20);
        const uint16_t instruction = 0x7000 | (registerIndex << 8) | increment;
        const uint8_t expectedValue = initialValue + increment;
        CAPTURE(increment);

        cpu.execute(instruction);

        REQUIRE(cpu.vxRegister(reg) == expectedValue);
    }
}

TEST_CASE("0x8**0 instructions assign the value of one register to another") {
    CPU cpu;
    const uint8_t register1Index = GENERATE(0, 15);
    const uint8_t register2Index = GENERATE(1, 2);
    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const uint8_t initialValue = GENERATE(0x00, 0x10);
    const uint8_t targetValue = GENERATE(0x00, 0x20);
    const uint16_t instruction = 0x8000 | (register1Index << 8) | (register2Index << 4);
    CAPTURE(register1Index, register2Index, initialValue, targetValue);
    cpu.vxRegister(register1) = initialValue;
    cpu.vxRegister(register2) = targetValue;

    cpu.execute(instruction);

    REQUIRE(cpu.vxRegister(register1) == targetValue);
}

TEST_CASE("Bitwise instruction tests") {
    CPU cpu;
    const uint8_t register1Index = GENERATE(0, 15);
    const uint8_t register2Index = GENERATE(1, 2);
    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const uint8_t value1 = GENERATE(0x00, 0xFF);
    const uint8_t value2 = GENERATE(0x00, 0xFF);
    CAPTURE(register1Index, register2Index, value1, value2);

    cpu.vxRegister(register1) = value1;
    cpu.vxRegister(register2) = value2;

    SECTION("0x8**1 instructions calculate the bitwise-or result of two registers") {
        const uint16_t instruction = 0x8001 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 | value2;

        cpu.execute(instruction);

        REQUIRE(cpu.vxRegister(register1) == expectedValue);
    }

    SECTION("0x8**2 instructions calculate the bitwise-and result of two registers") {
        const uint16_t instruction = 0x8002 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 & value2;

        cpu.execute(instruction);

        REQUIRE(cpu.vxRegister(register1) == expectedValue);
    }

    SECTION("0x8**3 instructions calculate the bitwise-xor result of two registers") {
        const uint16_t instruction = 0x8003 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 ^ value2;

        cpu.execute(instruction);

        REQUIRE(cpu.vxRegister(register1) == expectedValue);
    }
}

TEST_CASE("Arithmetic instruction tests") {
    CPU cpu;
    const uint8_t register1Index = GENERATE(0, 14, 15);
    const uint8_t register2Index = GENERATE(1, 2);
    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const uint8_t value1 = GENERATE(0x00, 0x10, 0xFF);
    const uint8_t value2 = GENERATE(0x00, 0x10, 0xFF);
    cpu.vxRegister(register1) = value1;
    cpu.vxRegister(register2) = value2;
    CAPTURE(register1Index, register2Index, value1, value2);

    SECTION("0x8**4 instructions calculate the sum of two registers with carry") {
        const uint16_t instruction = 0x8004 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 + value2;
        const uint8_t expectedCarry = value1 + value2 > 0xFF ? 1 : 0;

        cpu.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(cpu.vxRegister(register1) == expectedValue);
        }
        REQUIRE(cpu.vxRegister(VxRegister::VF) == expectedCarry);
    }

    SECTION("0x8**5 instructions calculate the difference between two registers with borrow") {
        const uint16_t instruction = 0x8005 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value1 - value2;
        const uint8_t expectedBorrow = value1 < value2 ? 1 : 0;

        cpu.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(cpu.vxRegister(register1) == expectedValue);
        }
        REQUIRE(cpu.vxRegister(VxRegister::VF) == expectedBorrow);
    }

    SECTION("0x8**6 instructions right-shifts one register value while saving the discarded bit") {
        const uint16_t instruction = 0x8006 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value2 >> 1;
        const uint8_t discardedBit = value2 & 0x01;

        cpu.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(cpu.vxRegister(register1) == expectedValue);
        }
        REQUIRE(cpu.vxRegister(register2) == value2);
        REQUIRE(cpu.vxRegister(VxRegister::VF) == discardedBit);
    }

    SECTION("0x8**7 instructions calculate the difference between two registers inverting the registers") {
        const uint16_t instruction = 0x8007 | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value2 - value1;
        const uint8_t expectedBorrow = value2 < value1 ? 1 : 0;

        cpu.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(cpu.vxRegister(register1) == expectedValue);
        }
        REQUIRE(cpu.vxRegister(VxRegister::VF) == expectedBorrow);
    }

    SECTION("0x8**E instructions left-shifts one register value while saving the discarded bit") {
        const uint16_t instruction = 0x800E | (register1Index << 8) | (register2Index << 4);
        const uint8_t expectedValue = value2 << 1;
        const uint8_t discardedBit = value2 & 0x80 ? 1 : 0;

        cpu.execute(instruction);

        if (register1 != VxRegister::VF) {
            REQUIRE(cpu.vxRegister(register1) == expectedValue);
        }
        REQUIRE(cpu.vxRegister(register2) == value2);
        REQUIRE(cpu.vxRegister(VxRegister::VF) == discardedBit);
    }
}
