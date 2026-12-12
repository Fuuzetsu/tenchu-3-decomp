#include "game_math.h"
#include "linkage.h"

extern "C" float sinf(float radians);
extern "C" float cosf(float radians);

// Only the four varying coefficients are overwritten on each call.
DATA_SECTION Matrix4 rotationX = {{{
    {1, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 1},
}}};
DATA_SECTION Matrix4 rotationY = {{{
    {0, 0, 0, 0},
    {0, 1, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 1},
}}};
DATA_SECTION Matrix4 rotationZ = {{{
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 1, 0},
    {0, 0, 0, 1},
}}};

void applyRotationX(Matrix4 *out, const Matrix4 *in, float angle)
{
    float c = cosf(angle);
    float s = sinf(angle);
    rotationX.rows[1].y = c;
    rotationX.rows[2].y = -s;
    rotationX.rows[1].z = s;
    rotationX.rows[2].z = c;
    multiplyMatrices(out, &rotationX, in);
}

void applyRotationY(Matrix4 *out, const Matrix4 *in, float angle)
{
    float c = cosf(angle);
    float s = sinf(angle);
    rotationY.rows[0].x = c;
    rotationY.rows[2].x = s;
    rotationY.rows[0].z = -s;
    rotationY.rows[2].z = c;
    multiplyMatrices(out, &rotationY, in);
}

void applyRotationZ(Matrix4 *out, const Matrix4 *in, float angle)
{
    float cosineValue = cosf(angle);
    float sinValue = sinf(angle);
    rotationZ.rows[0].x = cosineValue;
    rotationZ.rows[0].y = sinValue;
    rotationZ.rows[1].x = -sinValue;
    rotationZ.rows[1].y = cosineValue;
    multiplyMatrices(out, &rotationZ, in);
}

void rotateXYZ(Matrix4 *out, const Matrix4 *in, const Vec4 *angles)
{
    applyRotationX(out, in, angles->x);
    applyRotationY(out, out, angles->y);
    // Only positive zero skips the final rotation.
    if (*(const unsigned *)&angles->z)
        applyRotationZ(out, out, angles->z);
}
