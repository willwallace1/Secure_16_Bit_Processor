#include "catch2/catch.hpp"
#include "../register.hpp"

TEST_CASE("The register is able to store a value", "[register]") {
    Register reg;

    SECTION("Simple value") {
        reg.writeRegister(1, 0x1111);
        REQUIRE(reg.readRegister(1) == 0x1111);
    }

    SECTION("Minimum value") {
        reg.writeRegister(1, 0x0000);
        REQUIRE(reg.readRegister(1) == 0x0000);
    }

    SECTION("Maximum value") {
        reg.writeRegister(1, 0xFFFF);
        REQUIRE(reg.readRegister(1) == 0xFFFF);
    }
}
TEST_CASE("The register can be inspected") {
    Register reg;

    reg.writeRegister(1, 0xAAFF);
    reg.writeRegister(3, 0xFFFF);
    reg.writeRegister(5, 0x0011);
    reg.writeRegister(7, 0x1111);
    reg.writeRegister(9, 0x1221);
    reg.writeRegister(11, 0xFADA);

    std::array<uint16_t, 16> expected{0, 0xAAFF, 0, 0xFFFF, 0, 0x0011, 0, 0x1111, 0, 0x1221, 0, 0xFADA, 0, 0, 0, 0};

    REQUIRE(reg.inspectRegister() == expected);
}
TEST_CASE("The register can be reset") {
    Register reg;

    reg.writeRegister(1, 0xAAFF);
    reg.writeRegister(3, 0xFFFF);
    reg.writeRegister(5, 0x0011);
    reg.writeRegister(7, 0x1111);
    reg.writeRegister(9, 0x1221);
    reg.writeRegister(11, 0xFADA);

    std::array<uint16_t, 16> expected = {};
    
    reg.resetRegisters();
    REQUIRE(reg.inspectRegister() == expected);
}
TEST_CASE("Register bounds checking") {
    Register reg;

    SECTION("No read of a register greater than 16") {
        REQUIRE_THROWS(reg.readRegister(16));
    }
    SECTION("No write of a register greater than 16") {
        REQUIRE_THROWS(reg.writeRegister(16, 0x1111));
    }
    SECTION("No write to the zero register") {
        REQUIRE_THROWS(reg.writeRegister(0, 0x1111));
        REQUIRE(reg.readRegister(0) == 0);
    }
}