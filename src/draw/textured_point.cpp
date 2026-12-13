#include "draw_packets.h"

void TexturedPoint::set(float x, float y, float z, unsigned color, float u, float v)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->color = color;
    this->u = u;
    this->v = v;
}
