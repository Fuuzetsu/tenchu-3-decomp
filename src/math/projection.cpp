#include "projection.h"

__declspec(align(16)) Matrix4 projection;

int fixedCoordinate(float value)
{
    return (int)(value * 16.0f);
}

void setProjection(const Matrix4 *source)
{
    projection.rows[0].x = source->rows[0].x;
    projection.rows[0].y = source->rows[0].y;
    projection.rows[0].z = source->rows[0].z;
    projection.rows[0].w = source->rows[0].w;
    projection.rows[1].x = source->rows[1].x;
    projection.rows[1].y = source->rows[1].y;
    projection.rows[1].z = source->rows[1].z;
    projection.rows[1].w = source->rows[1].w;
    projection.rows[2].x = source->rows[2].x;
    projection.rows[2].y = source->rows[2].y;
    projection.rows[2].z = source->rows[2].z;
    projection.rows[2].w = source->rows[2].w;
    projection.rows[3].x = source->rows[3].x;
    projection.rows[3].y = source->rows[3].y;
    projection.rows[3].z = source->rows[3].z;
    projection.rows[3].w = source->rows[3].w;
}

void projectHomogeneous(ProjectedPoint *out, const Vec4 *point)
{
    float x = projection.rows[0].x * point->x + projection.rows[0].y * point->y
            + projection.rows[0].z * point->z + projection.rows[0].w * point->w;
    float y = projection.rows[1].x * point->x + projection.rows[1].y * point->y
            + projection.rows[1].z * point->z + projection.rows[1].w * point->w;
    float z = projection.rows[2].x * point->x + projection.rows[2].y * point->y
            + projection.rows[2].z * point->z + projection.rows[2].w * point->w;
    // This path sums the fourth row with all four inputs set to one.
    float w = projection.rows[3].x * 1.0f + projection.rows[3].y * 1.0f
            + projection.rows[3].z * 1.0f + projection.rows[3].w * 1.0f;
    float q = 1.0f / w;
    x *= q;
    y *= q;
    z *= q;
    out->x = fixedCoordinate(x);
    out->y = fixedCoordinate(y);
    out->z = (int)z;
    out->w = w;
}

void projectPoints(int *out, const float *vertices, int count)
{
    for (int i = 0; i < count; ++i)
        projectHomogeneous((ProjectedPoint *)&out[i * 4], (const Vec4 *)&vertices[i * 4]);
}

void projectPoint(ProjectedPoint *out, const Vec4 *point)
{
    projectHomogeneous(out, point);
}

#pragma warning(push)
#pragma warning(disable: 4101)  // Unused local in the original frame.
int projectOutside(const IntVec4 *lower, const IntVec4 *upper, IntVec4 *out, const Vec4 *point)
{
    int inside;
    float x = projection.rows[0].x * point->x + projection.rows[0].y * point->y
            + projection.rows[0].z * point->z + projection.rows[0].w;
    float y = projection.rows[1].x * point->x + projection.rows[1].y * point->y
            + projection.rows[1].z * point->z + projection.rows[1].w;
    float z = projection.rows[2].x * point->x + projection.rows[2].y * point->y
            + projection.rows[2].z * point->z + projection.rows[2].w;
    float w = projection.rows[3].x * point->x + projection.rows[3].y * point->y
            + projection.rows[3].z * point->z + projection.rows[3].w;
    float q = 1.0f / w;
    out->x = fixedCoordinate(x * q);
    out->y = fixedCoordinate(y * q);
    out->z = (int)(z * q);
    out->w = (int)(w * q);
    // The caller supplies the low bound first. The Y test reads the
    // next vector at each address. Keep both original comparisons.
    if (out->x > lower[0].x || out->x < upper[0].x ||
        out->y > lower[1].x || out->y < upper[1].x)
        return 1;
    return 0;
}
#pragma warning(pop)
