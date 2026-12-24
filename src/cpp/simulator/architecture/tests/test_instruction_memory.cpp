#include "catch2/catch.hpp"
#include "instruction_memory.hpp"

TEST_CASE("Test load byte") {
    InstructionMemory instruction_memory;

    SECTION("Load byte into instruction memory") {
        instruction_memory.loadByte(4, 0b10100000);
        REQUIRE(instruction_memory.readByte(4) == 0b10100000);
    }
    SECTION("Minimum instruction memory byte load") {
        instruction_memory.loadByte(1, 0);
        REQUIRE(instruction_memory.readByte(1) == 0);
    }
    SECTION("Maximum instruction memory byte load") {
        instruction_memory.loadByte(3071, 0b11111111);
        REQUIRE(instruction_memory.readByte(3071) == 0b11111111);
    }
}
TEST_CASE("Test load instruction") {
    InstructionMemory instruction_memory;

    SECTION("Load instruction into instruction memory") {
        instruction_memory.loadInstruction(4, 0xAABBCCDD);
        REQUIRE(instruction_memory.readInstruction(4) == 0xAABBCCDD);
    }
    SECTION("Minimum instruction memory instruction load") {
        instruction_memory.loadInstruction(0, 0);
        REQUIRE(instruction_memory.readInstruction(0) == 0);
    }
    SECTION("Maximum instruction memory instruction load") {
        instruction_memory.loadInstruction(3068, 0xFFFFFFFF);
        REQUIRE(instruction_memory.readInstruction(3068) == 0xFFFFFFFF);
    }
}
TEST_CASE("Instruction memory bounds checks") {
    InstructionMemory instruction_memory;

    SECTION("Load byte out of bounds") {
        REQUIRE_THROWS(instruction_memory.loadByte(3072, 0xA1));
        REQUIRE_THROWS(instruction_memory.loadByte(4, -5));
        REQUIRE_THROWS(instruction_memory.loadByte(2048, 0x100));
    }
    SECTION("Load instruction out of bounds") {
        REQUIRE_THROWS(instruction_memory.loadInstruction(3067, 0xFFAAAA00));
        REQUIRE_THROWS(instruction_memory.loadInstruction(4, -31));
        REQUIRE_THROWS(instruction_memory.loadInstruction(2048, 0x100000000));
    }
}
TEST_CASE("Instruction memory reset") {
    InstructionMemory instruction_memory;
    std::array<uint8_t, 3072> expected = {};

    instruction_memory.loadInstruction(0, 0xAAFFEEDD);
    instruction_memory.loadByte(4, 0x10);
    instruction_memory.loadByte(6, 0x11);

    instruction_memory.resetMemory();

    REQUIRE(instruction_memory.inspectMemory() == expected);
}