#ifndef STATUS_FLAGS_HPP
#define STATUS_FLAGS_HPP

#include <cstdint>
#include <array>
#include <stdexcept>

class StatusFlags {
    private:
    int negative;
    int zero;
    int carry;
    int overflow;
    uint8_t flags;
    void refreshFlags();

    public:
    StatusFlags();
    int readFlag(char flag) const;
    void setFlag(char flag, int value);
    uint8_t inspectFlags() const;
    void setStatusFlags(uint8_t value);
    void resetFlags();
};


#endif // STATUS_FLAGS_HPP