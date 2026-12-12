#pragma once

// Only the interfaces used by the conversion paths are declared here.
// Several default constructors share an address in this build.
struct ApiVector3 {
    ApiVector3();
    float x, y, z;
};

struct ApiVector4 {
    ApiVector4();
    float x, y, z, w;
};

struct __declspec(align(16)) ApiMatrix {
    ApiMatrix();
    float m[4][4];
};

extern "C" {
float apiDot3(const ApiVector3 *a, const ApiVector3 *b);
ApiVector3 *apiCross3(ApiVector3 *out, const ApiVector3 *a, const ApiVector3 *b);
ApiVector3 *__stdcall apiNormalize3(ApiVector3 *out, const ApiVector3 *in);
ApiVector4 *__stdcall apiTransform4(ApiVector4 *out, const ApiVector4 *in, const ApiMatrix *matrix);
ApiMatrix *__stdcall apiMultiply(ApiMatrix *out, const ApiMatrix *a, const ApiMatrix *b);
}
