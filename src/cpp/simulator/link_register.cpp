#include "link_register.hpp"

LinkRegister::LinkRegister(){
    link_register = 0;
}
uint16_t LinkRegister::readLinkReg() const{
    return link_register;
}
void LinkRegister::setLinkReg(int value){
    if (value % 4 != 0) {
        throw std::invalid_argument("Link register address is 4-byte aligned");
    }
    else if (value > 4094 || value < 0){
        throw std::out_of_range("Value is outside the range of 12-bit binary");
    }
    else {
        link_register = value;
    }
}
void LinkRegister::resetLinkReg(){
    link_register = 0;
}