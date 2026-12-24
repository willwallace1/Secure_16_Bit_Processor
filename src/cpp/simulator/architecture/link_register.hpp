#ifndef LINK_REGISTER_HPP
#define LINK_REGISTER_HPP

#include <cstdint>
#include <stdexcept>

class LinkRegister{
    private:
    uint16_t link_register;

    public:
    LinkRegister();
    uint16_t readLinkReg() const;
    void setLinkReg(int value);
    void resetLinkReg();
};

#endif // LINK_REGISTER_HPP