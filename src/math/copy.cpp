#include "game_math.h"

extern "C" void *memcpy(void *dest, const void *src, unsigned size);

void copyVector(Vec4 *dest, const Vec4 *source)
{
    memcpy(dest, source, sizeof(Vec4));
}

void copyMatrix(Matrix4 *dest, const Matrix4 *source)
{
    memcpy(dest, source, sizeof(Matrix4));
}
