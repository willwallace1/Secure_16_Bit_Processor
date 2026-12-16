#include "stack_pointer.hpp"
    
StackPointer::StackPointer(){
    stack_pointer = 0;
}
uint16_t StackPointer::readStackPtr() const{
    return stack_pointer;
}
void StackPointer::setStackPtr(int value){
    if (value % 2 != 0) {
        throw std::invalid_argument("Stack pointer address is 2-byte aligned");
    }
    else if (value > 4094 || value < 0){
        throw std::out_of_range("Value is outside the range of 12-bit binary");
    }
    else {
        stack_pointer = value;
    }
}
void StackPointer::incStackPtr(){
    setStackPtr(stack_pointer + 2);
}
void StackPointer::decStackPtr(){
    setStackPtr(stack_pointer - 2);
}
void StackPointer::resetStackPtr(){
    stack_pointer = 0;
}