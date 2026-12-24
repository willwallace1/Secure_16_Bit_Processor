#ifndef DATA_MEMORY_HPP
#define DATA_MEMORY_HPP

#include <array>
#include <stdexcept>
#include <cstdint>

class DataMemory{
    private:
    std::array<uint8_t, 1024> data_memory;

    public:
    DataMemory();
    uint8_t readByte(int index) const;
    uint16_t readWord(int index) const;
    void writeByte(int index, uint8_t value);
    void writeWord(int index, uint16_t value);
    std::array<uint8_t, 1024> inspectMemory() const;
    void resetMemory();
};

#endif // DATA_MEMORY_HPP