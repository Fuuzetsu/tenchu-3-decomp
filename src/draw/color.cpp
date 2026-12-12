#include "draw_packets.h"

unsigned toARGB(unsigned rgba)
{
    unsigned char alpha8 = rgba >> 24;
    unsigned char blue8 = rgba >> 16;
    unsigned char green8 = rgba >> 8;
    unsigned char red8 = rgba;
    return ((alpha8 & 255u) << 24) | ((red8 & 255u) << 16) | ((green8 & 255u) << 8) | (blue8 & 255u);
}
