#pragma once

int truncateFloat(float value);

struct Vec4 {
    float x, y, z, w;
};

struct Matrix4 {
    Vec4 rows[4];
};

void copyVector(Vec4 *dest, const Vec4 *source);
void copyMatrix(Matrix4 *dest, const Matrix4 *source);

struct IntVec4 {
    int x, y, z, w;
};

void setOrigin(Vec4 *point);
void truncateVector(IntVec4 *out, const Vec4 *in);
void subtractVector(Vec4 *out, const Vec4 *a, const Vec4 *b);
void subtractPosition(Vec4 *out, const Vec4 *a, const Vec4 *b);
void scaleVector(Vec4 *out, const Vec4 *in, float factor);
void scaleXYZ(Vec4 *out, const Vec4 *in, float factor);
float dotXYZ(const Vec4 *a, const Vec4 *b);
void crossXYZ(Vec4 *out, const Vec4 *a, const Vec4 *b);

float randomUnit();
int randomInt();
int randomBelow(int limit);
float squareRoot(float value);
float lengthSquaredXYZ(const Vec4 *v);
float lengthSquared(const Vec4 *v);
float length(const Vec4 *v);
float distanceXYZ(const Vec4 *a, const Vec4 *b);
float distanceXZ(const Vec4 *a, const Vec4 *b);
float distanceSquared(const Vec4 *a, const Vec4 *b);
float horizontalDistanceSquared(const Vec4 *a, const Vec4 *b);

float absoluteValue(float value);
float wrapAngle(float angle);
signed char turnDistance(float *magnitude, float from, float to);
float relativeAngle(float x, float z, float heading);
float headingXZ(float x, float z);
float headingTo(const Vec4 *from, const Vec4 *to);

void addVector(Vec4 *out, const Vec4 *a, const Vec4 *b);
void addPosition(Vec4 *out, const Vec4 *delta);
void subtractPositionInPlace(Vec4 *out, const Vec4 *other);
void normalizeXYZ(Vec4 *v);
float dotProduct(const Vec4 *a, const Vec4 *b);
void perpendicularToEdge(const Vec4 *a, const Vec4 *b, const Vec4 *c, Vec4 *out);
