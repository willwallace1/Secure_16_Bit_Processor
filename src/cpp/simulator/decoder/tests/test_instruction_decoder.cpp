#include "catch2/catch.hpp"
#include "../instruction_decoder.hpp"

TEST_CASE("Check decode for R-type instruction"){
    DecodedInstruction result = decode(0x141316AA);

    REQUIRE(result.op == Opcode::DEC);
    REQUIRE(result.rd == 0x1);
    REQUIRE(result.rs1 == 0x3);
    REQUIRE(result.rs2 == 0x1);
    REQUIRE(result.immediate == 0);
    REQUIRE(result.jump_address == 0);
}
TEST_CASE("Check decode for the I-type instruction"){
    DecodedInstruction result = decode(0x01AABBCC);

    REQUIRE(result.op == Opcode::ADDI);
    REQUIRE(result.rd == 0xA);
    REQUIRE(result.rs1 == 0xA);
    REQUIRE(result.rs2 == 0);
    REQUIRE(result.immediate == 0xBBCC);
    REQUIRE(result.jump_address == 0);
}
TEST_CASE("Check decode for the J-type instruction"){
    DecodedInstruction result = decode(0x40FFFABC);

    REQUIRE(result.op == Opcode::JMP);
    REQUIRE(result.rd == 0);
    REQUIRE(result.rs1 == 0);
    REQUIRE(result.rs2 == 0);
    REQUIRE(result.immediate == 0);
    REQUIRE(result.jump_address == 0xABC);
}
TEST_CASE("Check decode for the N-type instruction"){
    DecodedInstruction result = decode(0x82FFFFFF);
    
    REQUIRE(result.op == Opcode::NOP);
    REQUIRE(result.rd == 0);
    REQUIRE(result.rs1 == 0);
    REQUIRE(result.rs2 == 0);
    REQUIRE(result.immediate == 0);
    REQUIRE(result.jump_address == 0);
}
TEST_CASE("Check for a faulty instruction"){
    REQUIRE_THROWS(decode(0x81FF10FF));
}