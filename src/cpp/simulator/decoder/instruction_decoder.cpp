#include "instruction_decoder.hpp"

DecodedInstruction decode(uint32_t instruction){
    DecodedInstruction decoded{};
    bool r_type{false};
    bool i_type{false};
    bool j_type{false};
    bool n_type{false};
    
    uint8_t instr_top_byte = static_cast<uint8_t>((instruction >> 24) & 0xFF);
    decoded.op = static_cast<Opcode>(instr_top_byte);

    switch(decoded.op) {
        case Opcode::ADD: {
            r_type = true;
            break;
        }
        case Opcode::SUB: {
            r_type = true;
            break;
        }
        case Opcode::INC: {
            r_type = true;
            break;
        }
        case Opcode::DEC: {
            r_type = true;
            break;
        }
        case Opcode::AND: {
            r_type = true;
            break;
        }
        case Opcode::OR: {
            r_type = true;
            break;
        }
        case Opcode::NOT: {
            r_type = true;
            break;
        }
        case Opcode::XOR: {
            r_type = true;
            break;
        }
        case Opcode::MOV: {
            r_type = true;
            break;
        }
        case Opcode::LDW: {
            r_type = true;
            break;
        }
        case Opcode::STW: {
            r_type = true;
            break;
        }
        case Opcode::LDB: {
            r_type = true;
            break;
        }
        case Opcode::STB: {
            r_type = true;
            break;
        }
        case Opcode::PUSH: {
            r_type = true;
            break;
        }
        case Opcode::POP: {
            r_type = true;
            break;
        }
        case Opcode::ADDI: {
            i_type = true;
            break;
        }
        case Opcode::SUBI: {
            i_type = true;
            break;
        }
        case Opcode::ANDI: {
            i_type = true;
            break;
        }
        case Opcode::ORI: {
            i_type = true;
            break;
        }
        case Opcode::LDI: {
            i_type = true;
            break;
        }
        case Opcode::SHL: {
            i_type = true;
            break;
        }
        case Opcode::SHR: {
            i_type = true;
            break;
        }
        case Opcode::JMP: {
            j_type = true;
            break;
        }
        case Opcode::BEQ: {
            j_type = true;
            break;
        }
        case Opcode::BNE: {
            j_type = true;
            break;
        }
        case Opcode::BLT: {
            j_type = true;
            break;
        }
        case Opcode::BGT: {
            j_type = true;
            break;
        }
        case Opcode::HALT: {
            n_type = true;
            break;
        }
        case Opcode::NOP: {
            n_type = true;
            break;
        }

    }

    if (r_type) {
        decoded.rd = static_cast<uint8_t>((instruction >> 20) & 0xF);
        decoded.rs1 = static_cast<uint8_t>((instruction >> 16) & 0xF);
        decoded.rs2 = static_cast<uint8_t>((instruction >> 12) & 0xF);
        return decoded;
    }
    else if (i_type) {
        decoded.rd = static_cast<uint8_t>((instruction >> 20) & 0xF);
        decoded.rs1 = static_cast<uint8_t>((instruction >> 16) & 0xF);
        decoded.immediate = static_cast<uint16_t>(instruction & 0xFFFF);
        return decoded;
    }
    else if (j_type) {
        decoded.jump_address = static_cast<uint16_t>(instruction & 0xFFF);
        return decoded;
    }
    else if (n_type) {
        return decoded;
    }
    else {
        throw std::invalid_argument("Opcode is not in ISA, not a valid instruction");
    }
}