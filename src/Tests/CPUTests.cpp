#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/generators/catch_generators_range.hpp"

import Emulator;
import UI;

TEST_CASE("Registers Vx can be independently read and written") {
    const uint8_t value1 { static_cast<uint8_t>(GENERATE(1, 2)) };
    const uint8_t value2 { static_cast<uint8_t>(2 - value1) };
    const uint8_t registerIndex1 { static_cast<uint8_t>(GENERATE(range(0, 15))) };
    const auto register1 { static_cast<VxRegister>(registerIndex1) };
    const auto register2 { static_cast<VxRegister>(GENERATE_COPY(range(registerIndex1 + 1, 16))) };
    CPU cpu;

    cpu.vxRegister(register1) = value1;
    cpu.vxRegister(register2) = value2;

    REQUIRE(cpu.vxRegister(register1) == value1);
    REQUIRE(cpu.vxRegister(register2) == value2);
    REQUIRE(static_cast<const CPU>(cpu).vxRegister(register1) == value1);
    REQUIRE(static_cast<const CPU>(cpu).vxRegister(register2) == value2);
}

TEST_CASE("Register I can contain 12 bits wide values") {
    CPU cpu;
    const uint16_t value { static_cast<uint16_t>(GENERATE(range(0, 0xFFF))) };

    cpu.iRegister() = value;

    REQUIRE(cpu.iRegister() == value);
    REQUIRE(static_cast<const CPU>(cpu).iRegister() == value);
}

TEST_CASE("0x6*** instructions set the value chosen on the right register") {
    CPU cpu;
    const uint8_t registerIndex { static_cast<uint8_t>(GENERATE(range(0, 15))) };
    const uint8_t value { static_cast<uint8_t>(GENERATE(0x00, 0xFF)) };
    const uint16_t instruction { static_cast<uint16_t>(0x6000 | (registerIndex << 8) | value) };

    cpu.execute(instruction);

    REQUIRE(cpu.vxRegister(static_cast<VxRegister>(registerIndex)) == value);
}
