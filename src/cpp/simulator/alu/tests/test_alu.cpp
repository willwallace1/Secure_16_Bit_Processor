#include "catch2/catch.hpp"
#include "../alu.hpp"

TEST_CASE("Test ADD ALU operation and flags") {
    SECTION("Basic ADD verification") {
        ALU result = executeALU(Opcode::ADD, 0x1111, 0x2222);

        REQUIRE(result.result == 0x3333);
        REQUIRE(result.flags == 0);
    }
    SECTION("Zero and Carry ADD verification") {
        ALU result = executeALU(Opcode::ADD, 0xFFFF, 0x0001);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0110);
    }
    SECTION("Overflow ADD verification") {
        ALU result = executeALU(Opcode::ADD, 0x8000, 0x8000);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0111);
    }
    SECTION("Negative ADD result") {
        ALU result = executeALU(Opcode::ADD, 0x7FFF, 0x0001);

        REQUIRE(result.result == 0x8000);
        REQUIRE(result.flags == 0b1001);
    }
}
TEST_CASE("Test ADDI ALU operation and flags") {
    SECTION("Basic ADDI verification") {
        ALU result = executeALU(Opcode::ADDI, 0x1111, 0x2222);

        REQUIRE(result.result == 0x3333);
        REQUIRE(result.flags == 0);
    }
    SECTION("Zero and Carry ADDI verification") {
        ALU result = executeALU(Opcode::ADDI, 0xFFFF, 0x0001);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0110);
    }
    SECTION("Overflow ADDI verification") {
        ALU result = executeALU(Opcode::ADDI, 0x8000, 0x8000);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0111);
    }
    SECTION("Negative ADDI result") {
        ALU result = executeALU(Opcode::ADDI, 0x7FFF, 0x0001);

        REQUIRE(result.result == 0x8000);
        REQUIRE(result.flags == 0b1001);
    }
}
TEST_CASE("Test SUB ALU operation and flags") {
    SECTION("Basic SUB verification") {
        ALU result = executeALU(Opcode::SUB, 0x2222, 0x1111);

        REQUIRE(result.result == 0x1111);
        REQUIRE(result.flags == 0);
    }
    SECTION("SUB zero verification") {
        ALU result = executeALU(Opcode::SUB, 0x2222, 0x2222);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0100);
    }
    SECTION("Overflow SUB verification") {
        ALU result = executeALU(Opcode::SUB, 0x7FFF, 0xFFFF);

        REQUIRE(result.result == 0x8000);
        REQUIRE(result.flags == 0b1011);
    }
    SECTION("Negative and carry SUB result") {
        ALU result = executeALU(Opcode::SUB, 0x9000, 0x0001);

        REQUIRE(result.result == 0x8FFF);
        REQUIRE(result.flags == 0b1000);
    }
}
TEST_CASE("Test SUBI ALU operation and flags") {
    SECTION("Basic SUBI verification") {
        ALU result = executeALU(Opcode::SUBI, 0x2222, 0x1111);

        REQUIRE(result.result == 0x1111);
        REQUIRE(result.flags == 0);
    }
    SECTION("SUBI zero verification") {
        ALU result = executeALU(Opcode::SUBI, 0x2222, 0x2222);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0100);
    }
    SECTION("Overflow SUBI verification") {
        ALU result = executeALU(Opcode::SUBI, 0x7FFF, 0xFFFF);

        REQUIRE(result.result == 0x8000);
        REQUIRE(result.flags == 0b1011);
    }
    SECTION("Negative SUBI result") {
        ALU result = executeALU(Opcode::SUBI, 0x9000, 0x0001);

        REQUIRE(result.result == 0x8FFF);
        REQUIRE(result.flags == 0b1000);
    }
}
TEST_CASE("Test INC ALU operation and flags") {
    SECTION("Basic INC verification") {
        ALU result = executeALU(Opcode::INC, 0x1111, 0);

        REQUIRE(result.result == 0x1112);
        REQUIRE(result.flags == 0b0000);
    }
    SECTION("INC carry and zero") {
        ALU result = executeALU(Opcode::INC, 0xFFFF, 0);

        REQUIRE(result.result == 0x0000);
        REQUIRE(result.flags == 0b0110);
    }
    SECTION("INC negative and overflow") {
        ALU result = executeALU(Opcode::INC, 0x7FFF, 0);

        REQUIRE(result.result == 0x8000);
        REQUIRE(result.flags == 0b1001);
    }
}
TEST_CASE("Test DEC ALU operation and flags") {
    SECTION("Basic DEC verification") {
        ALU result = executeALU(Opcode::DEC, 0x1111, 0);

        REQUIRE(result.result == 0x1110);
        REQUIRE(result.flags == 0b0000);
    }
    SECTION("DEC zero check") {
        ALU result = executeALU(Opcode::DEC, 0x0001, 0);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0100);
    }
    SECTION("DEC negative and carry") {
        ALU result = executeALU(Opcode::DEC, 0, 0);

        REQUIRE(result.result == 0xFFFF);
        REQUIRE(result.flags == 0b1010);
    }
    SECTION("DEC overflow check") {
        ALU result = executeALU(Opcode::DEC, 0x8000, 0);

        REQUIRE(result.result == 0x7FFF);
        REQUIRE(result.flags == 0b0001);
    }
}