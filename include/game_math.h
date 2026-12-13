#pragma once

int truncateFloat(float value);

// Preserve a single-precision load in VC7.1 before a copy or comparison.
// Without this expression it can load the next pointer first or copy via an integer.
#define FLOAT_COMPONENT(value) ((void)0, (value))

struct Vec4 {
    float x, y, z, w;
};

struct Matrix4 {
    union {
        Vec4 rows[4];
        float elements[4][4];
    };
};

void cubicSpline(Vec4 *out, float t, const Vec4 *a, const Vec4 *b, const Vec4 *c, const Vec4 *d);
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
float lengthXYZ(const Vec4 *v);
float distanceY(const Vec4 *a, const Vec4 *b);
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
void addScaledVector(Vec4 *dest, const Vec4 *src, float amount);
void addPosition(Vec4 *out, const Vec4 *delta);
void subtractInPlace(Vec4 *out, const Vec4 *other);
void subtractPositionInPlace(Vec4 *out, const Vec4 *other);
void normalizeXYZ(Vec4 *v);
float dotProduct(const Vec4 *a, const Vec4 *b);
void perpendicularToEdge(const Vec4 *a, const Vec4 *b, const Vec4 *c, Vec4 *out);

void floatVector(Vec4 *out, const IntVec4 *in);
void identityMatrix(Matrix4 *out);
void inverseMatrix(Matrix4 *out, const Matrix4 *in);
void viewMatrix(Matrix4 *out, const Vec4 *position, const Vec4 *forward, const Vec4 *vertical);
void rotateZ(Matrix4 *out, const Matrix4 *in, float angle);
void rotateY(Matrix4 *out, const Matrix4 *in, float angle);
void rotateX(Matrix4 *out, const Matrix4 *in, float angle);
void combineMatrices(Matrix4 *out, const Matrix4 *a, const Matrix4 *b);
void multiplyMatrices(Matrix4 *out, const Matrix4 *a, const Matrix4 *b);
float matrixDot(const Vec4 *a, const Vec4 *b);
void assignMatrix(Matrix4 *out, const Matrix4 *in);
void assignVector(Vec4 *out, const Vec4 *in);
void rotateZYX(Matrix4 *out, const Matrix4 *in, const Vec4 *angles);
void scaleBasis(Matrix4 *out, const Matrix4 *in, float factor);
void scaleBasisInPlace(Matrix4 *matrix, float factor);
void scaleMatrix(Matrix4 *out, const Matrix4 *in, float factor);
void scaleMatrixInPlace(Matrix4 *matrix, float factor);

void interpolateVector(Vec4 *out, const Vec4 *start, const Vec4 *end, float weight);
float sineDegrees(int degrees);
float cosineDegrees(int degrees);
float sine(float radians);
float cosine(float radians);
float approximateTangent(float radians);
void invertMatrix(const Matrix4 *in, Matrix4 *out);

void zeroVector(Vec4 *out);
void multiplyVector(Vec4 *out, const Vec4 *a, const Vec4 *b);
void anglesBetween(Vec4 *out, const Vec4 *from, const Vec4 *to);
void directionAngles(Vec4 *out, const Vec4 *direction);
void triangleNormal(Vec4 *out, const Vec4 *a, const Vec4 *b, const Vec4 *c);
void unitSurfaceNormal(Vec4 *out, const Vec4 *a, const Vec4 *b, const Vec4 *c);

void applyRotationX(Matrix4 *out, const Matrix4 *in, float angle);
void applyRotationY(Matrix4 *out, const Matrix4 *in, float angle);
void applyRotationZ(Matrix4 *out, const Matrix4 *in, float angle);
void rotateXYZ(Matrix4 *out, const Matrix4 *in, const Vec4 *angles);

void normalizedVector(Vec4 *out, const Vec4 *in);
void addVectorInPlace(Vec4 *out, const Vec4 *delta);
void squareVector(Vec4 *out, const Vec4 *in);
void offsetAlong(Vec4 *out, const Vec4 *base, const Vec4 *direction, float amount);
void addDisplacement(Vec4 *out, const Vec4 *delta, const Vec4 *base);
void scaleXYZInPlace(Vec4 *v, float factor);
void translateMatrix(Matrix4 *out, const Matrix4 *in, const Vec4 *translation);
void applyMatrix(Vec4 *out, const Matrix4 *matrix, const Vec4 *point);
void setTranslation(Matrix4 *matrix, const Vec4 *position);
void squareActorDelta(Vec4 *out, const Vec4 *v);
void divideVector(Vec4 *out, const Vec4 *in, float divisor);
void normalizeIntoXYZ(Vec4 *out, const Vec4 *in);

void blendXYZ(Vec4 *out, const Vec4 *a, const Vec4 *b, float weight);
