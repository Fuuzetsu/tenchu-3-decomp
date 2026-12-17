#pragma once

#include "game_math.h"

// Only the interfaces used by the conversion paths are declared here.
// Several default constructors share an address in this build.
struct ApiVector3 {
    operator const float *() const;
    int operator!=(const ApiVector3 &other) const;
    operator float *();
    ApiVector3();
    ApiVector3(float x, float y, float z);
    ApiVector3 operator+(const ApiVector3 &other) const;
    ApiVector3 operator-(const ApiVector3 &other) const;
    ApiVector3 &operator+=(const ApiVector3 &other);
    ApiVector3 &operator-=(const ApiVector3 &other);
    ApiVector3 &operator*=(float factor);
    ApiVector3 &operator/=(float divisor);
    ApiVector3 operator*(float factor) const;
    float x, y, z;
};

struct ApiVector4 : Vec4 {
#ifdef __GNUC__
    ApiVector4() = default;
#else
    ApiVector4();
#endif
    operator float *();
    ApiVector4(float x, float y, float z, float w);
    ApiVector4 &operator/=(float divisor);
};

struct __declspec(align(16)) ApiMatrix : Matrix4 {
#ifdef __GNUC__
    ApiMatrix() = default;
    using Matrix4::operator=;
#else
    ApiMatrix();
#endif
    ApiMatrix(float m11, float m12, float m13, float m14,
              float m21, float m22, float m23, float m24,
              float m31, float m32, float m33, float m34,
              float m41, float m42, float m43, float m44);
    operator float *();
    ApiMatrix &operator*=(const ApiMatrix &rhs);
    ApiMatrix operator*(const ApiMatrix &rhs) const;
};

void vectorToApi(ApiVector3 *out, const Vec4 *in);

extern "C" {
ApiMatrix *apiIdentity(ApiMatrix *out);
ApiMatrix *__stdcall apiInverse(ApiMatrix *out, float *determinant, const ApiMatrix *in);
ApiMatrix *__stdcall apiPerspectiveOffCenter(ApiMatrix *out, float left, float right, float bottom,
                                            float top, float nearPlane, float farPlane);
ApiMatrix *__stdcall apiView(ApiMatrix *out, const ApiVector3 *eye, const ApiVector3 *target, const ApiVector3 *up);
ApiMatrix *__stdcall apiScaling(ApiMatrix *out, float x, float y, float z);
ApiMatrix *__stdcall apiTranslation(ApiMatrix *out, float x, float y, float z);
ApiMatrix *__stdcall apiRotateX(ApiMatrix *out, float angle);
ApiMatrix *__stdcall apiRotateY(ApiMatrix *out, float angle);
ApiMatrix *__stdcall apiRotateZ(ApiMatrix *out, float angle);
ApiMatrix *__stdcall apiYawPitchRoll(ApiMatrix *out, float yaw, float pitch, float roll);
float apiLength3(const ApiVector3 *v);
float apiDot3(const ApiVector3 *a, const ApiVector3 *b);
ApiVector3 *apiCross3(ApiVector3 *out, const ApiVector3 *a, const ApiVector3 *b);
ApiVector3 *__stdcall apiNormalize3(ApiVector3 *out, const ApiVector3 *in);
ApiVector4 *__stdcall apiNormalize4(ApiVector4 *out, const ApiVector4 *in);
ApiVector4 *apiScale4(ApiVector4 *out, const ApiVector4 *in, float scale);
ApiVector3 *__stdcall apiTransformCoord(ApiVector3 *out, const ApiVector3 *in, const Matrix4 *matrix);
ApiVector4 *__stdcall apiTransform4(ApiVector4 *out, const ApiVector4 *in, const Matrix4 *matrix);
ApiMatrix *__stdcall apiMultiply(ApiMatrix *out, const ApiMatrix *a, const ApiMatrix *b);
}

struct ApiQuaternion {
    ApiQuaternion();
    float x, y, z, w;
};

extern "C" {
ApiQuaternion *__stdcall apiRotationFromMatrix(ApiQuaternion *out, const ApiMatrix *matrix);
ApiQuaternion *__stdcall apiSlerp(ApiQuaternion *out, const ApiQuaternion *from,
                                  const ApiQuaternion *to, float weight);
ApiQuaternion *__stdcall apiMultiplyRotation(ApiQuaternion *out, const ApiQuaternion *first,
                                             const ApiQuaternion *second);
ApiMatrix *__stdcall apiRotationMatrix(ApiMatrix *out, const ApiQuaternion *rotation);
ApiQuaternion *apiIdentityRotation(ApiQuaternion *out);
ApiVector3 *apiInterpolate3(ApiVector3 *out, const ApiVector3 *from,
                            const ApiVector3 *to, float weight);
}

extern "C" ApiMatrix *__stdcall apiTranspose(ApiMatrix *out, const ApiMatrix *in);
