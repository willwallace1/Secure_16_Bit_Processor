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
TEST_CASE("Test AND ALU operation and flags") {
    SECTION("Basic AND check") {
        ALU result = executeALU(Opcode::AND, 0x1111, 0x1010);

        REQUIRE(result.result == 0x1010);
        REQUIRE(result.flags == 0b0000);
    }
    SECTION("Minimum AND check and zero flag") {
        ALU result = executeALU(Opcode::AND, 0, 0);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0100);
    }
    SECTION("Large AND check and negative flag") {
        ALU result = executeALU(Opcode::AND, 0x8FF0, 0xFF1E);

        REQUIRE(result.result == 0x8F10);
        REQUIRE(result.flags == 0b1000);
    }
}
TEST_CASE("Test ANDI ALU operation and flags") {
    SECTION("Basic ANDI check") {
        ALU result = executeALU(Opcode::ANDI, 0x1111, 0x1010);

        REQUIRE(result.result == 0x1010);
        REQUIRE(result.flags == 0b0000);
    }
    SECTION("Minimum ANDI check and zero flag") {
        ALU result = executeALU(Opcode::ANDI, 0, 0);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0100);
    }
    SECTION("Large ANDI check and negative flag") {
        ALU result = executeALU(Opcode::ANDI, 0x8FF0, 0xFF1E);

        REQUIRE(result.result == 0x8F10);
        REQUIRE(result.flags == 0b1000);
    }
}
TEST_CASE("Test OR ALU operation and flags") {
    SECTION("Basic OR check") {
        ALU result = executeALU(Opcode::OR, 0x1111, 0x1010);

        REQUIRE(result.result == 0x1111);
        REQUIRE(result.flags == 0b0000);
    }
    SECTION("Minimum OR check and zero flag") {
        ALU result = executeALU(Opcode::OR, 0, 0);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0100);
    }
    SECTION("Maximum OR check and negative flag") {
        ALU result = executeALU(Opcode::OR, 0x8000, 0xFFFF);

        REQUIRE(result.result == 0xFFFF);
        REQUIRE(result.flags == 0b1000);
    }
}
TEST_CASE("Test ORI ALU operation and flags") {
    SECTION("Basic ORI check") {
        ALU result = executeALU(Opcode::ORI, 0x1111, 0x1010);

        REQUIRE(result.result == 0x1111);
        REQUIRE(result.flags == 0b0000);
    }
    SECTION("Minimum ORI check and zero flag") {
        ALU result = executeALU(Opcode::ORI, 0, 0);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0100);
    }
    SECTION("Maximum ORI check and negative flag") {
        ALU result = executeALU(Opcode::ORI, 0x8000, 0xFFFF);

        REQUIRE(result.result == 0xFFFF);
        REQUIRE(result.flags == 0b1000);
    }
}
TEST_CASE("Test XOR ALU operation and flags") {
    SECTION("Basic XOR check") {
        ALU result = executeALU(Opcode::XOR, 0x1111, 0x1010);

        REQUIRE(result.result == 0x0101);
        REQUIRE(result.flags == 0b0000);
    }
    SECTION("Minimum XOR check and zero flag") {
        ALU result = executeALU(Opcode::XOR, 0, 0);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0100);
    }
    SECTION("Large XOR check and negative flag") {
        ALU result = executeALU(Opcode::XOR, 0xF1A5, 0x7E5A);

        REQUIRE(result.result == 0x8FFF);
        REQUIRE(result.flags == 0b1000);
    }
}
TEST_CASE("Test NOT ALU operation and flags") {
    SECTION("Basic NOT check") {
        ALU result = executeALU(Opcode::NOT, 0x1111, 0);

        REQUIRE(result.result == 0xEEEE);
        REQUIRE(result.flags == 0b1000);
    }
    SECTION("Large NOT check and zero flag") {
        ALU result = executeALU(Opcode::NOT, 0xFFFF, 0);

        REQUIRE(result.result == 0);
        REQUIRE(result.flags == 0b0100);
    }
}
TEST_CASE("Test SHL ALU operation and flags") {
    SECTION("Basic SHL check") {
        ALU result = executeALU(Opcode::SHL, 0x0003, 2);

        REQUIRE(result.result == 0x000C);
        REQUIRE(result.flags == 0b0000);
    }
    SECTION("SHL check for negative flag") {
        ALU result = executeALU(Opcode::SHL, 0x4001, 1);

        REQUIRE(result.result == 0x8002);
        REQUIRE(result.flags == 0b1000);
    }
    SECTION("SHL check for zero and carry flag") {
        ALU result = executeALU(Opcode::SHL, 0x8000, 1);

        REQUIRE(result.result == 0x0000);
        REQUIRE(result.flags == 0b0110);
    }
    SECTION("Invalid SHL amount") {
        REQUIRE_THROWS(executeALU(Opcode::SHL, 0x0111, 16));
    }
}
TEST_CASE("Test SHR ALU operation and flags") {
    SECTION("Basic SHR check") {
        ALU result = executeALU(Opcode::SHR, 0x000C, 2);

        REQUIRE(result.result == 0x0003);
        REQUIRE(result.flags == 0b0000);
    }
    SECTION("SHR check for zero and carry flag") {
        ALU result = executeALU(Opcode::SHR, 0x0002, 2);

        REQUIRE(result.result == 0x0000);
        REQUIRE(result.flags == 0b0110);
    }
    SECTION("Invalid SHR amount") {
        REQUIRE_THROWS(executeALU(Opcode::SHR, 0x0111, 16));
    }
}