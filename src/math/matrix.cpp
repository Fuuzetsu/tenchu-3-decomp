#include "game_math.h"
#include "math_api.h"

extern "C" void *memcpy(void *dest, const void *src, unsigned size);

void floatVector(Vec4 *out, const IntVec4 *in)
{
    out->x = (float)in->x;
    out->y = (float)in->y;
    out->z = (float)in->z;
    out->w = (float)in->w;
}

void identityMatrix(Matrix4 *out)
{
    ApiMatrix identity;
    apiIdentity(&identity);
    assignMatrix(out, &identity);
}

void vectorToApi(ApiVector3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void viewMatrix(Matrix4 *out, const Vec4 *position, const Vec4 *forward, const Vec4 *vertical)
{
    ApiMatrix view;
    ApiVector3 eye, direction, up;
    vectorToApi(&eye, position);
    vectorToApi(&direction, forward);
    vectorToApi(&up, vertical);
    direction = eye + direction;
    apiView(&view, &eye, &direction, &up);
    assignMatrix(out, &view);
}

void rotateZ(Matrix4 *out, const Matrix4 *in, float angle)
{
    ApiMatrix base, rotation;
    assignMatrix(&base, in);
    apiRotateZ(&rotation, angle);
    apiMultiply(&base, &base, &rotation);
    assignMatrix(out, &base);
}

void rotateY(Matrix4 *out, const Matrix4 *in, float angle)
{
    ApiMatrix base, rotation;
    assignMatrix(&base, in);
    apiRotateY(&rotation, angle);
    apiMultiply(&base, &base, &rotation);
    assignMatrix(out, &base);
}

void rotateX(Matrix4 *out, const Matrix4 *in, float angle)
{
    ApiMatrix base, rotation;
    assignMatrix(&base, in);
    apiRotateX(&rotation, angle);
    apiMultiply(&base, &base, &rotation);
    assignMatrix(out, &base);
}

void combineMatrices(Matrix4 *out, const Matrix4 *a, const Matrix4 *b)
{
    ApiMatrix first, second;
    assignMatrix(&first, a);
    assignMatrix(&second, b);
    apiMultiply(&first, &second, &first);
    assignMatrix(out, &first);
}

float matrixDot(const Vec4 *a, const Vec4 *b)
{
    return dotXYZ(a, b);
}

void assignMatrix(Matrix4 *out, const Matrix4 *in)
{
    out->rows[0].x = in->rows[0].x;
    out->rows[0].y = in->rows[0].y;
    out->rows[0].z = in->rows[0].z;
    out->rows[0].w = in->rows[0].w;
    out->rows[1].x = in->rows[1].x;
    out->rows[1].y = in->rows[1].y;
    out->rows[1].z = in->rows[1].z;
    out->rows[1].w = in->rows[1].w;
    out->rows[2].x = in->rows[2].x;
    out->rows[2].y = in->rows[2].y;
    out->rows[2].z = in->rows[2].z;
    out->rows[2].w = in->rows[2].w;
    out->rows[3].x = in->rows[3].x;
    out->rows[3].y = in->rows[3].y;
    out->rows[3].z = in->rows[3].z;
    out->rows[3].w = in->rows[3].w;
}

void assignVector(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void rotateZYX(Matrix4 *out, const Matrix4 *in, const Vec4 *angles)
{
    Matrix4 work;
    rotateZ(&work, in, angles->z);
    rotateY(&work, &work, angles->y);
    rotateX(out, &work, angles->x);
}

void scaleBasis(Matrix4 *out, const Matrix4 *in, float factor)
{
    scaleXYZ(&out->rows[0], &in->rows[0], factor);
    scaleXYZ(&out->rows[1], &in->rows[1], factor);
    scaleXYZ(&out->rows[2], &in->rows[2], factor);
    memcpy(&out->rows[3], &in->rows[3], sizeof(Vec4));
}

void scaleBasisInPlace(Matrix4 *matrix, float factor)
{
    scaleXYZ(&matrix->rows[0], &matrix->rows[0], factor);
    scaleXYZ(&matrix->rows[1], &matrix->rows[1], factor);
    scaleXYZ(&matrix->rows[2], &matrix->rows[2], factor);
}

void scaleMatrix(Matrix4 *out, const Matrix4 *in, float factor)
{
    scaleBasis(out, in, factor);
}

void scaleMatrixInPlace(Matrix4 *matrix, float factor)
{
    scaleBasisInPlace(matrix, factor);
}

void multiplyMatrices(Matrix4 *out, const Matrix4 *a, const Matrix4 *b)
{
    combineMatrices(out, a, b);
}

void translateMatrix(Matrix4 *out, const Matrix4 *in, const Vec4 *translation)
{
    ApiMatrix base, shift;
    assignMatrix(&base, in);
    apiTranslation(&shift, translation->x, translation->y, translation->z);
    apiMultiply(&base, &base, &shift);
    assignMatrix(out, &base);
}

void applyMatrix(Vec4 *out, const Matrix4 *matrix, const Vec4 *point)
{
    ApiMatrix base;
    ApiVector4 v;
    assignMatrix(&base, matrix);
    assignVector(&v, point);
    apiTransform4(&v, &v, &base);
    assignVector(out, &v);
}

void setTranslation(Matrix4 *matrix, const Vec4 *position)
{
    matrix->rows[3].x = position->x;
    matrix->rows[3].y = position->y;
    matrix->rows[3].z = position->z;
    matrix->rows[3].w = position->w;
}

void inverseMatrix(Matrix4 *out, const Matrix4 *in)
{
    ApiMatrix result;
    assignMatrix(&result, in);
    apiInverse(&result, 0, &result);
    assignMatrix(out, &result);
}
