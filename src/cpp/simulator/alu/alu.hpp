#ifndef ALU_HPP
#define ALU_HPP

#include "../decoder/instruction_decoder.hpp"

#include <stdexcept>
#include <cstdint>

struct ALU {
    uint16_t result;
    uint8_t flags; // NZCO
};

ALU executeALU(Opcode op, uint16_t opa, uint16_t opb);

#endif // ALU_HPP