#include "catch2/catch.hpp"
#include "../data_memory.hpp"

TEST_CASE("Test write byte into data memory") {
    DataMemory data_memory;

    SECTION("Write byte into data memory") {
        data_memory.writeByte(4, 0x11);
        REQUIRE(data_memory.readByte(4) == 0x11);
    }
    SECTION("Minimum byte write into data memory") {
        data_memory.writeByte(1, 0);
        REQUIRE(data_memory.readByte(1) == 0);
    }
    SECTION("Maximum byte write into data memory") {
        data_memory.writeByte(1023, 0xFF);
        REQUIRE(data_memory.readByte(1023) == 0xFF);
    }
}
TEST_CASE("Test write word into data memory") {
    DataMemory data_memory;

    SECTION("Write word into data memory") {
        data_memory.writeWord(4, 0x1111);
        REQUIRE(data_memory.readWord(4) == 0x1111);
    }
    SECTION("Minimum word write into data memory") {
        data_memory.writeWord(0, 0);
        REQUIRE(data_memory.readWord(0) == 0x0000);
    }
    SECTION("Maximum word write into data memory") {
        data_memory.writeWord(1022, 0xFFFF);
        REQUIRE(data_memory.readWord(1022) == 0xFFFF);
    }
}
TEST_CASE("Data memory bounds checking") {
    DataMemory data_memory;

    SECTION("Write byte out of bounds") {
        REQUIRE_THROWS(data_memory.writeByte(1024, 0x11));
    }
    SECTION("Write word out of bounds") {
        REQUIRE_THROWS(data_memory.writeWord(1024, 0x1111));
    }
}
TEST_CASE("Data memory reset check") {
    DataMemory data_memory;
    std::array<uint8_t, 1024> expected = {};

    data_memory.writeWord(0, 0x1111);
    data_memory.writeByte(2, 0xA1);
    data_memory.writeByte(3, 0x11);

    data_memory.resetMemory();
     
    REQUIRE(data_memory.inspectMemory() == expected);
}