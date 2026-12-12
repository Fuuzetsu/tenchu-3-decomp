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
