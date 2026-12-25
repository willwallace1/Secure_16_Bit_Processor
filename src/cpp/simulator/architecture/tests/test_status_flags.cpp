#include "catch2/catch.hpp"
#include "../status_flags.hpp"

TEST_CASE("Test each signal flag to be set"){
    StatusFlags status_flags;

    SECTION("Check negative") {
        status_flags.setFlag('N', 1);
        REQUIRE(status_flags.readFlag('N') == 1);
    }
    SECTION("Check zero") {
        status_flags.setFlag('Z', 1);
        REQUIRE(status_flags.readFlag('Z') == 1);
    }
    SECTION("Check carry") {
        status_flags.setFlag('C', 1);
        REQUIRE(status_flags.readFlag('C') == 1);
    }
    SECTION("Check overflow") {
        status_flags.setFlag('O', 1);
        REQUIRE(status_flags.readFlag('O') == 1);
    }
}
TEST_CASE("Test invalid flag values and flag chars") {
    StatusFlags status_flags;

    SECTION("Check invalid chars") {
        REQUIRE_THROWS(status_flags.setFlag('A', 1));
        REQUIRE_THROWS(status_flags.setFlag('V', 1));
    }
    SECTION("Check invalid values") {
        REQUIRE_THROWS(status_flags.setFlag('Z', 3));
        REQUIRE_THROWS(status_flags.setFlag('Z', -1));
    }
}
TEST_CASE("Inspect all flag value") {
    StatusFlags status_flags;

    status_flags.setFlag('N', 1);
    status_flags.setFlag('Z', 0);
    status_flags.setFlag('C', 0);
    status_flags.setFlag('O', 1);

    REQUIRE(status_flags.inspectFlags() == 0b00001001);
}
TEST_CASE("Reset the status flags") {
    StatusFlags status_flags;
    
    status_flags.setFlag('N', 1);
    status_flags.setFlag('Z', 0);
    status_flags.setFlag('C', 0);
    status_flags.setFlag('O', 1);

    status_flags.resetFlags();

    REQUIRE(status_flags.inspectFlags() == 0b00000000);
}