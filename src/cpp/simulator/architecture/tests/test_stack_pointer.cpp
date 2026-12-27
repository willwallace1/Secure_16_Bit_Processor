#include "catch2/catch.hpp"
#include "../stack_pointer.hpp"

TEST_CASE("Set stack pointer values") {
    StackPointer stack_pointer;

    SECTION("Basic value set") {
        stack_pointer.setStackPtr(12);
        REQUIRE(stack_pointer.readStackPtr() == 12);
    }
    SECTION("Minimum stack pointer value") {
        stack_pointer.setStackPtr(0);
        REQUIRE(stack_pointer.readStackPtr() == 0);
    }
    SECTION("Maximum stack pointer value") {
        stack_pointer.setStackPtr(1022);
        REQUIRE(stack_pointer.readStackPtr() == 1022);
    }
}

TEST_CASE("Stack pointer bounds checks") {
    StackPointer stack_pointer;

    SECTION("Value below zero") {
        REQUIRE_THROWS(stack_pointer.setStackPtr(-1));
    }
    SECTION("Value above 12 bits") {
        REQUIRE_THROWS(stack_pointer.setStackPtr(4097));
    }
    SECTION("Value not 2-byte aligned") {
        REQUIRE_THROWS(stack_pointer.setStackPtr(2047));
    }
}

TEST_CASE("Stack pointer increment and decrement testing") {
    StackPointer stack_pointer;

    SECTION("Increment stack pointer") {
        stack_pointer.setStackPtr(12);

        stack_pointer.incStackPtr();
        stack_pointer.incStackPtr();
        stack_pointer.incStackPtr();

        REQUIRE(stack_pointer.readStackPtr() == 18);
    }
    SECTION("Decrement stack pointer") {
        stack_pointer.setStackPtr(12);

        stack_pointer.decStackPtr();
        stack_pointer.decStackPtr();
        stack_pointer.decStackPtr();

        REQUIRE(stack_pointer.readStackPtr() == 6);
    }
}

TEST_CASE("Stack pointer reset check") {
    StackPointer stack_pointer;

    stack_pointer.setStackPtr(12);
    stack_pointer.incStackPtr();
    stack_pointer.incStackPtr();
    stack_pointer.decStackPtr();

    stack_pointer.resetStackPtr();

    REQUIRE(stack_pointer.readStackPtr() == 0);
}