#include "data_memory.hpp"

DataMemory::DataMemory(){
    data_memory = {};
}
uint8_t DataMemory::readByte(int index) const{
    if (index > 1023 || index < 0){
        throw std::out_of_range("Data memory index is outside of the 1KiB range");
    }
    else {
        return data_memory[index];
    }
}
uint16_t DataMemory::readWord(int index) const{
    if(index % 2 != 0) {
        throw std::invalid_argument("Data words are 2-byte aligned, must start at a memory address that is a multiple of 2");
    }
    else if (index > 1022 || index < 0){
        throw std::out_of_range("Data memory index is outside of the 1KiB range");
    }
    else {
        return (
            (static_cast<uint16_t>((data_memory[index]) << 8)) | 
            (static_cast<uint16_t>(data_memory[index + 1]))
        );
    }
}
void DataMemory::writeByte(int index, uint8_t value){
    if (index > 1023 || index < 0){
        throw std::out_of_range("Data memory index is outside of the 1KiB range");
    }
    else {
        data_memory[index] = value;
    }
}
void DataMemory::writeWord(int index, uint16_t value){
    if(index % 2 != 0) {
        throw std::invalid_argument("Data words are 2-byte aligned, must start at a memory address that is a multiple of 2");
    }
    else if (index > 1022 || index < 0){
        throw std::out_of_range("Data memory index is outside of the 1KiB range");
    }
    else {
        data_memory[index] = static_cast<uint8_t>(value >> 8);
        data_memory[index + 1] = static_cast<uint8_t>(value);
    }
}
std::array<uint8_t, 1024> DataMemory::inspectMemory() const{
    return data_memory;
}
void DataMemory::resetMemory(){
    data_memory = {};
}