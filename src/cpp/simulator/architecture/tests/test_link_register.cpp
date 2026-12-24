#include "catch2/catch.hpp"
#include "../link_register.hpp"

TEST_CASE("Set link register value") {
    LinkRegister link_register;

    SECTION("Set link register") {
        link_register.setLinkReg(16);
        REQUIRE(link_register.readLinkReg() == 16);
    }
    SECTION("Set minimum link register") {
        link_register.setLinkReg(0);
        REQUIRE(link_register.readLinkReg() == 0);
    }
    SECTION("Set maximum link register") {
        link_register.setLinkReg(4092);
        REQUIRE(link_register.readLinkReg() == 4092);
    }
}

TEST_CASE("Link register bounds check") {
    LinkRegister link_register;

    SECTION("Link register greater than 12 bits") {
        REQUIRE_THROWS(link_register.setLinkReg(4097));
    }
    SECTION("Link register less than 0") {
        REQUIRE_THROWS(link_register.setLinkReg(-1));
    }
    SECTION("Link register is not 4-byte aligned") {
        REQUIRE_THROWS(link_register.setLinkReg(33));
    }
}

TEST_CASE("Reset link register") {
    LinkRegister link_register;

    link_register.setLinkReg(32);

    link_register.resetLinkReg();
    REQUIRE(link_register.readLinkReg() == 0);
}