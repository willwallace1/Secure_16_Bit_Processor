#include "register.hpp"

Register::Register() {
    gen_purpose_reg = {};
}

uint16_t Register::readRegister(int index) const{
    if (index > 15 || index < 0) {
        throw std::out_of_range("Invalid index");
    }
    else{
        return gen_purpose_reg[index];
    }
}

void Register::writeRegister(int index, uint16_t value){
    if (index > 15 || index < 0) {
        throw std::out_of_range("Invalid index");
    }
    else if (index == 0) {
        throw std::invalid_argument("Zero register cannot be written");
    }
    else {
        gen_purpose_reg[index] = value;
    }
}

void Register::resetRegisters(){
    gen_purpose_reg = {};
}

std::array <uint16_t, 16> Register::inspectRegister() const{
    return gen_purpose_reg;
}