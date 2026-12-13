#pragma once

// Shared device stand-ins for the motion and mesh pass tests.
// Only translation matrices are supplied to the inverse operation.
#include "math_api.h"
#include "render.h"
#include <cassert>

Matrix4 identity;
ApiMatrix modelViewTransform;
static Matrix4 projection;
static void initView()
{
    for (int i = 0; i < 4; ++i)
        identity.elements[i][i] = 1;
    projection = identity;
}

#ifndef HOST_VECTOR3_CTOR
#define HOST_VECTOR3_CTOR
ApiVector3::ApiVector3() {}
#endif
ApiVector3::ApiVector3(float a, float b, float c) : x(a), y(b), z(c) {}
ApiVector4::ApiVector4() {}
ApiMatrix::ApiMatrix() {}

int GetTransform(TransformSlot slot, Matrix4 *out)
{
    assert(slot == ViewSlot || slot == ProjectionSlot || slot == WorldSlot);
    *out = slot == ProjectionSlot ? projection : identity;
    return 0;
}

ApiMatrix *apiMultiply(ApiMatrix *out, const ApiMatrix *a, const ApiMatrix *b)
{
    Matrix4 temp = {};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            for (int i = 0; i < 4; ++i)
                temp.elements[r][c] += a->elements[r][i] * b->elements[i][c];
    static_cast<Matrix4 &>(*out) = temp;
    return out;
}

ApiMatrix &ApiMatrix::operator*=(const ApiMatrix &rhs)
{
    return *apiMultiply(this, this, &rhs);
}

ApiMatrix ApiMatrix::operator*(const ApiMatrix &rhs) const
{
    ApiMatrix result;
    return *apiMultiply(&result, this, &rhs);
}

ApiVector4 *apiTransform4(ApiVector4 *out, const ApiVector4 *in, const Matrix4 *matrix)
{
    const float source[] = {in->x, in->y, in->z, in->w};
    float dest[4] = {};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            dest[c] += source[r] * matrix->elements[r][c];
    *static_cast<Vec4 *>(out) = {dest[0], dest[1], dest[2], dest[3]};
    return out;
}

ApiVector3 *apiTransformCoord(ApiVector3 *out, const ApiVector3 *in, const Matrix4 *matrix)
{
    ApiVector4 point;
    static_cast<Vec4 &>(point) = {in->x, in->y, in->z, 1};
    apiTransform4(&point, &point, matrix);
    *out = ApiVector3(point.x / point.w, point.y / point.w, point.z / point.w);
    return out;
}

ApiMatrix::operator float *() { return elements[0]; }

ApiMatrix *apiInverse(ApiMatrix *out, float *, const ApiMatrix *in)
{
    // Synthetic world matrices here only translate.
    *out = *in;
    for (int i = 0; i < 3; ++i) {
        assert(in->elements[i][i] == 1);
        out->elements[3][i] *= -1;
    }
    return out;
}
