#include "status_flags.hpp"

StatusFlags::StatusFlags(){
    negative = 0;
    zero = 0;
    carry = 0;
    overflow = 0;
    flags = 0;
}
void StatusFlags::refreshFlags(){
    flags = static_cast<uint8_t>(((negative & 1) << 3) | ((zero & 1) << 2) | ((carry & 1) << 1) | (overflow & 1));
}
int StatusFlags::readFlag(char flag) const{
    if (flag == 'N') {
        return negative;
    }
    else if (flag == 'Z') {
        return zero;
    }
    else if (flag == 'C') {
        return carry;
    }
    else if (flag == 'O') {
        return overflow;
    }
    else {
        throw std::invalid_argument("Status flag value does not exist");
    }
}
void StatusFlags::setFlag(char flag, int value){
    if (value == 0 || value == 1) {
        if (flag == 'N') {
            negative = value;
            refreshFlags();
        }
        else if (flag == 'Z') {
            zero = value;
            refreshFlags();
        }
        else if (flag == 'C') {
            carry = value;
            refreshFlags();
        }
        else if (flag == 'O') {
            overflow = value;
            refreshFlags();
        }
        else {
            throw std::invalid_argument("Status flag value does not exist");
        }
    }
    else {
        throw std::out_of_range("Value is not in 1-bit binary");
    }
}
uint8_t StatusFlags::inspectFlags() const{
    return flags;
}
void StatusFlags::setStatusFlags(uint8_t value){
    int bit3 = (value >> 3) & 1;
    int bit2 = (value >> 2) & 1;
    int bit1 = (value >> 1) & 1;
    int bit0 = value & 1;
    if (value > 0b00001111) {
        throw std::out_of_range("Status flag value exceeds 4-bits");
    }
    else {
        negative = bit3;
        zero = bit2;
        carry = bit1;
        overflow = bit0;
        refreshFlags();
    }
}
void StatusFlags::resetFlags(){
    negative = 0;
    zero = 0;
    carry = 0;
    overflow = 0;
    refreshFlags();
}