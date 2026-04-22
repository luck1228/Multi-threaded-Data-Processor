#ifndef PACKET_HPP
#define PACKET_HPP

#include <cstdint>

struct PacketHeader{
    uint32_t signature;
    uint8_t type;
    uint32_t length;
};

#endif