#include "alu.hpp"

ALU executeALU(Opcode op, uint16_t opa, uint16_t opb) {
    ALU result{};
    int n{0};
    int z{0};
    int c{0};
    int o{0};

    switch(op) {
        case Opcode::ADD : 
        case Opcode::ADDI : {
            uint32_t sum = opa + opb;
            result.result = static_cast<uint16_t>((sum) & 0xFFFF);

            n = ((sum >> 15) & 1);
            if ((sum & 0xFFFF) == 0x0000) {
                z = 1;
            }
            c = ((sum >> 16) & 1);
            if ((((opa >> 15) & 1) == ((opb >> 15) & 1)) && (((result.result >> 15) & 1) != ((opa >> 15) & 1))) {
                o = 1;
            }
            break;
        }

        case Opcode::SUB :
        case Opcode::SUBI : {
            uint32_t difference = opa - opb;
            result.result = static_cast<uint16_t>((difference) & 0xFFFF);

            n = ((difference >> 15) & 1);
            if ((difference & 0xFFFF) == 0) {
                z = 1;
            }
            if (opa < opb) {
                c = 1;
            }
            if ((((opa >> 15) & 1) != ((opb >> 15) & 1)) && (((result.result >> 15) & 1) != ((opa >> 15) & 1))) {
                o = 1;
            }
            break;
        }
        case Opcode::INC : {
            uint32_t inc_result = opa + 1;
            result.result = static_cast<uint16_t>((inc_result) & 0xFFFF);

            n = ((inc_result >> 15) & 1);
            if ((inc_result & 0xFFFF) == 0) {
                z = 1;
            }
            if (opa == 0xFFFF) {
                c = 1;
            }
            if (opa == 0x7FFF) {
                o = 1;
            }
            break;
        }
        case Opcode::DEC : {
            uint32_t dec_result = opa - 1;
            result.result = static_cast<uint16_t>((dec_result) & 0xFFFF);

            n = ((dec_result >> 15) & 1);
            if ((dec_result & 0xFFFF) == 0) {
                z = 1;
            }
            if (opa == 0x0000) {
                c = 1;
            }
            if (opa == 0x8000) {
                o = 1;
            }
            break;
        }
        case Opcode::AND :
        case Opcode::ANDI : {
            result.result = opa & opb;

            n = ((result.result >> 15) & 1);
            if ((result.result & 0xFFFF) == 0) {
                z = 1;
            }
            break;
        }
        case Opcode::OR :
        case Opcode::ORI : {
            result.result = opa | opb;

            n = ((result.result >> 15) & 1);
            if ((result.result & 0xFFFF) == 0) {
                z = 1;
            }
            break;
        }
        case Opcode::XOR : {
            result.result = opa ^ opb;

            n = ((result.result >> 15) & 1);
            if ((result.result & 0xFFFF) == 0) {
                z = 1;
            }
            break;
        }
        case Opcode::NOT : {
            result.result = ~opa;

            n = ((result.result >> 15) & 1);
            if ((result.result & 0xFFFF) == 0) {
                z = 1;
            }
            break;
        }
        case Opcode::SHL : {
            if (opb > 15) {
                throw std::invalid_argument("A shift value greater than 15 is not valid within the ISA");
            }
            else {
                result.result = opa << opb;

                n = ((result.result >> 15) & 1);
                if ((result.result & 0xFFFF) == 0) {
                    z = 1;
                }
                if (opb != 0) {
                    c = (opa >> (16 - opb)) & 1;
                }
            }
            break;
        }
        case Opcode::SHR : {
            if (opb > 15) {
                throw std::invalid_argument("A shift value greater than 15 is not valid within the ISA");
            }
            else {
                result.result = opa >> opb;

                n = ((result.result >> 15) & 1);
                if ((result.result & 0xFFFF) == 0) {
                    z = 1;
                }
                if (opb != 0) {
                    c = (opa >> (opb - 1)) & 1;
                }
            }
            break;
        }

        default : {
            throw std::invalid_argument("Invalid ALU opcode, either opcode does not exist or does not require ALU operation");
        }
    }
    result.flags = ((n & 1) << 3) | ((z & 1) << 2) | ((c & 1) << 1) | ((o & 1) << 0);
    return result;
}