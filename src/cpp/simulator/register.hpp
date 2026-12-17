#ifndef REGISTER_HPP
#define REGISTER_HPP

#include <array>
#include <cstdint>
#include <stdexcept>

class Register {
    private:
    std::array <uint16_t, 16> gen_purpose_reg;

    public:
    Register();
    uint16_t readRegister(int index) const;
    void writeRegister(int index, uint16_t value);
    void resetRegisters();
    std::array <uint16_t, 16> inspectRegister() const;
};

#endif // REGISTER_HPP