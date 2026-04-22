#include <cstdint>

struct PacketHEader{
    uint32_t signature;
    uint8_t type;
    uint32_t length;
};