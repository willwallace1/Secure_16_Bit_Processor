#include "catch2/catch.hpp"
#include "../processor.hpp"

TEST_CASE("Test single cycle") {
    Processor processor;
    
    processor.getRegister().writeRegister(2, 0x1111);
    processor.getRegister().writeRegister(3, 0x2222);

    processor.getInstructionMemory().loadInstruction(0,0x12123FFF);
    
    processor.singleStep();

    REQUIRE(processor.getRegister().readRegister(1) == 0xEEEF);
    REQUIRE(processor.getRegister().readRegister(2) == 0x1111);
    REQUIRE(processor.getRegister().readRegister(3) == 0x2222);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1010);
    REQUIRE(processor.getProgramCounter().readPC() == 0x0004);
}
TEST_CASE("Test 5 instructions cycle") {
    Processor processor;

    // Load 0x1111 into R2
    // Load 0x2222 into R3
    // R2 - R3 = R1
    // R2 + R3 = R4
    // HALT
    
    processor.getInstructionMemory().loadInstruction(0, 0x502F1111);
    processor.getInstructionMemory().loadInstruction(4, 0x503F2222);
    processor.getInstructionMemory().loadInstruction(8, 0x12123FFF);
    processor.getInstructionMemory().loadInstruction(12, 0x11423FFF);
    processor.getInstructionMemory().loadInstruction(16, 0x80FFFFFF);

    processor.run(10);

    REQUIRE(processor.getRegister().readRegister(1) == 0xEEEF);
    REQUIRE(processor.getRegister().readRegister(2) == 0x1111);
    REQUIRE(processor.getRegister().readRegister(3) == 0x2222);
    REQUIRE(processor.getRegister().readRegister(4) == 0x3333);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b0000);
    REQUIRE(processor.getProgramCounter().readPC() == 0x0010);
}