#include "catch2/catch.hpp"
#include "../program_counter.hpp"

TEST_CASE("Testing set PC") {
    ProgramCounter pc;

    SECTION("Basic PC Set") {
        pc.setPC(0x114);
        REQUIRE(pc.readPC() == 0x114);
    }
    SECTION("Minimum PC Value") {
        pc.setPC(0x000);
        REQUIRE(pc.readPC() == 0x000);
    }
    SECTION("Maximum PC Value") {
        pc.setPC(0xFFC);
        REQUIRE(pc.readPC() == 0xFFC);
    }
}
TEST_CASE("PC Bounds checking") {
    ProgramCounter pc;

    SECTION("PC above 12-bits") {
        REQUIRE_THROWS(pc.setPC(0x1000));
    }
    SECTION("PC not multiple of 4") {
        REQUIRE_THROWS(pc.setPC(4093));
    }
}
TEST_CASE("Check increment") {
    ProgramCounter pc;

    pc.setPC(96);
    pc.incPC();
    pc.incPC();
    pc.incPC();

    REQUIRE(pc.readPC() == 0x6C);
}
TEST_CASE("Check reset") {
    ProgramCounter pc;

    pc.setPC(28);
    pc.resetPC();

    REQUIRE(pc.readPC() == 0);
}