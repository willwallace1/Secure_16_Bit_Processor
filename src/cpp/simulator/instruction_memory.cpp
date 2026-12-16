#include "instruction_memory.hpp"

InstructionMemory::InstructionMemory(){
    instruction_memory = {};
}
uint8_t InstructionMemory::readByte(int index) const{
    if (index > 3071 || index < 0){
        throw std::out_of_range("Instruction memory index is outside of the 3KiB range");
    }
    else {
        return instruction_memory[index];
    }
}
uint32_t InstructionMemory::readInstruction(int index) const{
    if(index % 4 != 0) {
        throw std::invalid_argument("Instructions are 4-byte aligned, must start at a memory address that is a multiple of 4");
    }
    else if (index > 3068 || index < 0){
        throw std::out_of_range("Instruction memory index is outside of the 3KiB range");
    }
    else {
        return (
            (static_cast<uint32_t>((instruction_memory[index]) << 24)) | 
            (static_cast<uint32_t>((instruction_memory[index + 1]) << 16)) |
            (static_cast<uint32_t>((instruction_memory[index + 2]) << 8)) | 
            (static_cast<uint32_t>(instruction_memory[index + 3]))
        );
    }
}
void InstructionMemory::loadByte(int index, uint8_t value){
    if (index > 3071 || index < 0){
        throw std::out_of_range("Instruction memory index is outside of the 3KiB range");
    }
    else {
        instruction_memory[index] = value;
    }
}
void InstructionMemory::loadInstruction(int index, uint32_t value){
    if(index % 4 != 0) {
        throw std::invalid_argument("Instructions are 4-byte aligned, must start at a memory address that is a multiple of 4");
    }
    else if (index > 3068 || index < 0){
        throw std::out_of_range("Instruction memory index is outside of the 3KiB range");
    }
    else {
        instruction_memory[index] = static_cast<uint8_t>(value >> 24);
        instruction_memory[index + 1] = static_cast<uint8_t>(value >> 16);
        instruction_memory[index + 2] = static_cast<uint8_t>(value >> 8);
        instruction_memory[index + 3] = static_cast<uint8_t>(value);
    }
}
std::array<uint8_t, 3072> InstructionMemory::inspectMemory() const{
    return instruction_memory;
}
void InstructionMemory::resetMemory(){
    instruction_memory = {};
}