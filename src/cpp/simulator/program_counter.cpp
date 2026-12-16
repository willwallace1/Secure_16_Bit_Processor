#include "program_counter.hpp"

ProgramCounter::ProgramCounter(){
    program_counter = 0;
}

uint16_t ProgramCounter::readPC() const{
    return program_counter;
}

void ProgramCounter::setPC(uint16_t value){
    if (value > 4095) {
        throw std::out_of_range("PC value exceeds boundaries");
    }
    else if (value % 4 != 0) {
        throw std::invalid_argument("PC value is not 4-byte aligned");
    }
    else {
        program_counter = value;
    }
}

void ProgramCounter::incPC(){
    setPC(program_counter + 4);
}

void ProgramCounter::resetPC(){
    program_counter = 0;
}