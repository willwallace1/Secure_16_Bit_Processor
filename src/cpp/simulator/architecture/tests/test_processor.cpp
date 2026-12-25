#include "catch2/catch.hpp"
#include "../processor.hpp"

TEST_CASE("Test processor reset") {
    Processor processor;

    std::array<uint16_t, 16> expected_general_purpose = {};
    std::array<uint8_t, 3072> expected_instruction_mem = {0, 0, 0, 0xFF, 0xAA, 0xBB, 0xCC, 0xDD};
    std::array<uint8_t, 1024> expected_data_mem = {0, 0x10, 0xAA, 0xFF};

    processor.getRegister().writeRegister(1, 0xAACC);
    processor.getRegister().writeRegister(3, 0x1111);
    processor.getProgramCounter().setPC(12);
    processor.getStatusFlags().setStatusFlags(0b1101);
    processor.getStackPointer().setStackPtr(22);
    processor.getLinkRegister().setLinkReg(1024);
    processor.getInstructionMemory().loadInstruction(4, 0xAABBCCDD);
    processor.getInstructionMemory().loadByte(3, 0xFF);
    processor.getDataMemory().writeWord(2, 0xAAFF);
    processor.getDataMemory().writeByte(1, 0x10);
    
    processor.resetProcessor();

    REQUIRE(processor.getRegister().inspectRegister() == expected_general_purpose);
    REQUIRE(processor.getProgramCounter().readPC() == 0);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0);
    REQUIRE(processor.getStackPointer().readStackPtr() == 0);
    REQUIRE(processor.getLinkRegister().readLinkReg() == 0);
    REQUIRE(processor.getInstructionMemory().inspectMemory() == expected_instruction_mem);
    REQUIRE(processor.getDataMemory().inspectMemory() == expected_data_mem);
}
TEST_CASE("Test processor clear") {
    Processor processor;

    std::array<uint16_t, 16> expected_general_purpose = {0, 0xAACC, 0, 0x1111};
    std::array<uint8_t, 3072> expected_instruction_mem = {};
    std::array<uint8_t, 1024> expected_data_mem = {};

    processor.getRegister().writeRegister(1, 0xAACC);
    processor.getRegister().writeRegister(3, 0x1111);
    processor.getProgramCounter().setPC(12);
    processor.getStatusFlags().setStatusFlags(0b1101);
    processor.getStackPointer().setStackPtr(22);
    processor.getLinkRegister().setLinkReg(1024);
    processor.getInstructionMemory().loadInstruction(4, 0xAABBCCDD);
    processor.getInstructionMemory().loadByte(3, 0xFF);
    processor.getDataMemory().writeWord(2, 0xAAFF);
    processor.getDataMemory().writeByte(1, 0x10);

    processor.clearProcessor();

    REQUIRE(processor.getRegister().inspectRegister() == expected_general_purpose);
    REQUIRE(processor.getProgramCounter().readPC() == 12);
    REQUIRE(processor.getStatusFlags().inspectFlags() == 0b1101);
    REQUIRE(processor.getStackPointer().readStackPtr() == 22);
    REQUIRE(processor.getLinkRegister().readLinkReg() == 1024);
    REQUIRE(processor.getInstructionMemory().inspectMemory() == expected_instruction_mem);
    REQUIRE(processor.getDataMemory().inspectMemory() == expected_data_mem);
}