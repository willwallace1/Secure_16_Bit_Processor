#ifndef PROGRAM_COUNTER_HPP
#define PROGRAM_COUNTER_HPP

#include <cstdint>
#include <stdexcept>

class ProgramCounter {
    private:
    uint16_t program_counter;

    public:
    ProgramCounter();
    uint16_t readPC() const;
    void setPC(uint16_t value);
    void incPC();
    void resetPC();
};

#endif // PROGRAM_COUNTER_HPP