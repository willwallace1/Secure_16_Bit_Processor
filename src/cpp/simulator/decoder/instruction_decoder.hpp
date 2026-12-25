#ifndef INSTRUCTION_DECODER_HPP
#define INSTRUCTION_DECODER_HPP

#include <cstdint>
#include <stdexcept>

enum class Opcode : uint8_t {
// R-type
    ADD = 0x11,
    SUB = 0x12,
    INC = 0x13,
    DEC = 0x14,
    AND = 0x21,
    OR = 0x22,
    NOT = 0x23,
    XOR = 0x24,
    MOV = 0x52,
    LDW = 0x61,
    STW = 0x62,
    LDB = 0x63,
    STB = 0x64,
    PUSH = 0x70,
    POP = 0x72,
// I-type
    ADDI = 0x01,
    SUBI = 0x02,
    ANDI = 0x03,
    ORI = 0x04,
    LDI = 0x50,
    SHL = 0x31,
    SHR = 0x32,
// J-type
    JMP = 0x40,
    BEQ = 0x41,
    BNE = 0x42,
    BLT = 0x43,
    BGT = 0x44,
// N-type
    HALT = 0x80,
    NOP = 0x82
};

struct DecodedInstruction {
    Opcode op;
    uint8_t rd;
    uint8_t rs1;
    uint8_t rs2;
    uint16_t immediate;
    uint16_t jump_address;    
};

DecodedInstruction decode(uint32_t instruction);

#endif // INSTRUCTION_DECODER_HPP