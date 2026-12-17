#ifndef STACK_POINTER_HPP
#define STACK_POINTER_HPP

#include <cstdint>
#include <stdexcept>

class StackPointer{
    private:
    uint16_t stack_pointer;

    public:
    StackPointer();
    uint16_t readStackPtr() const;
    void setStackPtr(int value);
    void incStackPtr();
    void decStackPtr();
    void resetStackPtr();
};


#endif // STACK_POINTER_HPP