#include "catch2/catch.hpp"
#include "../processor.hpp"

//==========================================================
//
//
// R-Type Instructions
//
//
//==========================================================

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
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0);
}
TEST_CASE("Test SUB instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x12123FFF);
    // Sub, Write R1, Read rs1: R2, Read rs2: R3.
    
    processor.getRegister().writeRegister(2, 0x1111);
    processor.getRegister().writeRegister(3, 0x2222);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xEEEF);
    REQUIRE(processor.getRegister().readRegister(2) == 0x1111);
    REQUIRE(processor.getRegister().readRegister(3) == 0x2222);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1010);
}
TEST_CASE("Test AND instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x21123FFF);
    // AND, Write R1, Read rs1: R2, Read rs2: R3.
    
    processor.getRegister().writeRegister(2, 0xFEFE);
    processor.getRegister().writeRegister(3, 0xEFEF);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xEEEE);
    REQUIRE(processor.getRegister().readRegister(2) == 0xFEFE);
    REQUIRE(processor.getRegister().readRegister(3) == 0xEFEF);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1000);
}
TEST_CASE("Test OR instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x22123FFF);
    // OR, Write R1, Read rs1: R2, Read rs2: R3.
    
    processor.getRegister().writeRegister(2, 0xF0F1);
    processor.getRegister().writeRegister(3, 0x0F0A);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xFFFB);
    REQUIRE(processor.getRegister().readRegister(2) == 0xF0F1);
    REQUIRE(processor.getRegister().readRegister(3) == 0x0F0A);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1000);
}
TEST_CASE("Test XOR instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x24123FFF);
    // XOR, Write R1, Read rs1: R2, Read rs2: R3.
    
    processor.getRegister().writeRegister(2, 0xF0F1);
    processor.getRegister().writeRegister(3, 0xFF0A);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0x0FFB);
    REQUIRE(processor.getRegister().readRegister(2) == 0xF0F1);
    REQUIRE(processor.getRegister().readRegister(3) == 0xFF0A);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b0000);
}
TEST_CASE("Test INC instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x131FFFFF);
    
    processor.getRegister().writeRegister(1, 0x8000);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0x8001);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1000);
}
TEST_CASE("Test DEC instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x141FFFFF);
    
    processor.getRegister().writeRegister(1, 0x8001);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0x8000);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1000);
}
TEST_CASE("Test NOT instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x2312FFFF);
    
    processor.getRegister().writeRegister(2, 0x8080);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0x7F7F);
    REQUIRE(processor.getRegister().readRegister(2) == 0x8080);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b0000);
}
TEST_CASE("Test MOV instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x5212FFFF);

    processor.getRegister().writeRegister(2, 0xFFAA);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xFFAA);
    REQUIRE(processor.getRegister().readRegister(2) == 0xFFAA);
}
TEST_CASE("Test LDW instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x6112FFFF);

    processor.getRegister().writeRegister(2, 0x0004);
    processor.getDataMemory().writeWord(4, 0xFFAA);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xFFAA);
    REQUIRE(processor.getRegister().readRegister(2) == 0x0004);
    REQUIRE(processor.getDataMemory().readWord(4) == 0xFFAA);
}
TEST_CASE("Test STW") {
    Processor processor;
    DecodedInstruction instruction = decode(0x62F12FFF);

    processor.getRegister().writeRegister(1, 0xFFAA);
    processor.getRegister().writeRegister(2, 0x0002);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xFFAA);
    REQUIRE(processor.getRegister().readRegister(2) == 0x0002);
    REQUIRE(processor.getDataMemory().readWord(2) == 0xFFAA);
}
TEST_CASE("Test LDB instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x6312FFFF);

    processor.getRegister().writeRegister(2, 0x0003);
    processor.getDataMemory().writeByte(3, 0xCC);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xCC);
    REQUIRE(processor.getRegister().readRegister(2) == 0x0003);
    REQUIRE(processor.getDataMemory().readByte(3) == 0xCC);
}
TEST_CASE("Test STB instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x64F12FFF);

    processor.getRegister().writeRegister(1, 0xCC);
    processor.getRegister().writeRegister(2, 0x0003);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xCC);
    REQUIRE(processor.getRegister().readRegister(2) == 0x0003);
    REQUIRE(processor.getDataMemory().readByte(3) == 0xCC);
}
TEST_CASE("Test PUSH instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x70F1FFFF);

    processor.getStackPointer().setStackPtr(0x2E0);
    processor.getRegister().writeRegister(1, 0xFFAA);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getDataMemory().readWord(0x2E0) == 0xFFAA);
    REQUIRE(processor.getRegister().readRegister(1) == 0xFFAA);
    REQUIRE(processor.getStackPointer().readStackPtr() == 0x2E2);
}
TEST_CASE("Test POP instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x721FFFFF);

    processor.getStackPointer().setStackPtr(0x2E0);
    processor.getDataMemory().writeWord(0x2DE, 0xFFAA);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getDataMemory().readWord(0x2DE) == 0xFFAA);
    REQUIRE(processor.getRegister().readRegister(1) == 0xFFAA);
    REQUIRE(processor.getStackPointer().readStackPtr() == 0x2DE);
}
//==========================================================
//
//
// I-Type Instructions
//
//
//==========================================================

TEST_CASE("Test ADDI instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x01122222);

    processor.getRegister().writeRegister(2, 0x1111);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0x3333);
    REQUIRE(processor.getRegister().readRegister(2) == 0x1111);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0);
}
TEST_CASE("Test SUBI instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x02122222);

    processor.getRegister().writeRegister(2, 0x1111);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xEEEF);
    REQUIRE(processor.getRegister().readRegister(2) == 0x1111);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1010);
}
TEST_CASE("Test ANDI instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x0312EFEF);

    processor.getRegister().writeRegister(2, 0xFEFE);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xEEEE);
    REQUIRE(processor.getRegister().readRegister(2) == 0xFEFE);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1000);
}
TEST_CASE("Test ORI instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x04120F0A);

    processor.getRegister().writeRegister(2, 0xF0F1);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xFFFB);
    REQUIRE(processor.getRegister().readRegister(2) == 0xF0F1);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1000);
}
TEST_CASE("Test LDI instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x501FFAFA);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0xFAFA);
}
TEST_CASE("Test SHL instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x31120002);

    processor.getRegister().writeRegister(2, 0x0003);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0x000C);
    REQUIRE(processor.getRegister().readRegister(2) == 0x0003);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b0000);
}
TEST_CASE("Test SHR instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x32120002);

    processor.getRegister().writeRegister(2, 0x000C);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getRegister().readRegister(1) == 0x0003);
    REQUIRE(processor.getRegister().readRegister(2) == 0x000C);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b0000);
}

//==========================================================
//
//
// J-Type Instructions
//
//
//==========================================================

TEST_CASE("Test JMP instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x40FFF1CC);

    processor.getProgramCounter().setPC(0x00C);
    
    processor.executeInstruction(instruction);

    REQUIRE(processor.getProgramCounter().readPC() == 0x1CC);
}
TEST_CASE("Test BEQ instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x41FFF1CC);

    processor.getProgramCounter().setPC(0x00C);
    processor.getStatusFlags().setStatusFlags(0b0100);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getProgramCounter().readPC() == 0x1CC);
}
TEST_CASE("Test BNE instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x42FFF1CC);

    processor.getProgramCounter().setPC(0x00C);
    processor.getStatusFlags().setStatusFlags(0b0000);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getProgramCounter().readPC() == 0x1CC);
}
TEST_CASE("Test BLT instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x43FFF1CC);

    processor.getProgramCounter().setPC(0x00C);
    processor.getStatusFlags().setStatusFlags(0b1000);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getProgramCounter().readPC() == 0x1CC);
}
TEST_CASE("Test BGT instruction") {
    Processor processor;
    DecodedInstruction instruction = decode(0x44FFF1CC);

    processor.getProgramCounter().setPC(0x00C);
    processor.getStatusFlags().setStatusFlags(0b1001);

    processor.executeInstruction(instruction);

    REQUIRE(processor.getProgramCounter().readPC() == 0x1CC);
}