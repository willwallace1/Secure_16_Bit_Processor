#ifndef INSTRUCTION_MEMORY_HPP
#define INSTRUCTION_MEMORY_HPP

#include <array>
#include <stdexcept>
#include <cstdint>

class InstructionMemory{
    private:
    std::array<uint8_t, 3072> instruction_memory;

    public:
    InstructionMemory();
    uint8_t readByte(int index) const;
    uint32_t readInstruction(int index) const;
    void loadByte(int index, uint8_t value);
    void loadInstruction(int index, uint32_t value);
    std::array<uint8_t, 3072> inspectMemory() const;
    void resetMemory();
};

#endif // INSTRUCTION_MEMORY_HPP