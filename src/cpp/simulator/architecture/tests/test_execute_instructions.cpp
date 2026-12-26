#include "catch2/catch.hpp"
#include "../processor.hpp"

TEST_CASE("Test ADD instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x11123FFF);
    // Add, Write R1, Read rs1: R2, Read rs2: R3.
    
    processor.getRegister().writeRegister(2, 0x1111);
    processor.getRegister().writeRegister(3, 0x2222);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0x3333);
    REQUIRE(processor.getRegister().readRegister(2) == 0x1111);
    REQUIRE(processor.getRegister().readRegister(3) == 0x2222);
}