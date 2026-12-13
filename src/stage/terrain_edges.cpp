#include "stage_maps.h"
#include "terrain.h"

// Project steep cell edges to the height of the moving object. Each
// axis uses the steeper of the two parallel sides of the quad.
int terrainEdges(const Vec4 *point, Vec4 *crossing, Vec4 *normal, int axes)
{
    struct {
        float maximum, slope;
        Vec4 direction;
        int result;
        float rise, relativeY, minimum;
        int i;
        float edge;
        Vec4 corner[4];
    } s;
    float other;
    s.result = 0;
    zeroVector(&s.direction);
    copyVector(crossing, point);
    if (!terrainQuad(point, s.corner))
        return 0;
    s.minimum = s.maximum = s.corner[0].y;
    for (s.i = 1; s.i < 4; ++s.i) {
        if (s.minimum > s.corner[s.i].y)
            s.minimum = s.corner[s.i].y;
        else if (s.corner[s.i].y > s.maximum)
            s.maximum = s.corner[s.i].y;
    }
    if (s.minimum > point->y)
        return 0;
    if (axes & EdgeX) {
        s.rise = s.corner[0].y - s.corner[1].y;
        other = s.corner[2].y - s.corner[3].y;
        if (s.rise > other) {
            s.rise = other;
            s.minimum = s.corner[2].y;
            s.maximum = s.corner[3].y;
        } else {
            s.minimum = s.corner[0].y;
            s.maximum = s.corner[1].y;
        }
        s.slope = s.rise / heightMapSpacing;
        if (-1.72f >= s.slope) {
            s.relativeY = point->y - s.maximum;
            s.edge = -heightMapSpacing * s.relativeY / s.rise + s.corner[1].x;
            crossing->x = s.edge;
            s.direction.x = 1.0f;
            s.result |= EdgeX;
            if (s.edge >= point->x)
                s.result |= InsideEdgeX;
        } else {
            s.rise = s.corner[1].y - s.corner[0].y;
            other = s.corner[3].y - s.corner[2].y;
            if (s.rise > other) {
                s.rise = other;
                s.minimum = s.corner[3].y;
                s.maximum = s.corner[2].y;
            } else {
                s.minimum = s.corner[1].y;
                s.maximum = s.corner[0].y;
            }
            s.slope = s.rise / heightMapSpacing;
            if (-1.72f >= s.slope) {
                s.relativeY = point->y - s.maximum;
                s.edge = s.relativeY * heightMapSpacing / s.rise + s.corner[0].x;
                crossing->x = s.edge;
                s.direction.x = -1.0f;
                s.result |= EdgeX;
                if (point->x >= s.edge)
                    s.result |= InsideEdgeX;
            }
        }
    }
    if (axes & EdgeZ) {
        s.rise = s.corner[0].y - s.corner[2].y;
        other = s.corner[1].y - s.corner[3].y;
        if (s.rise > other) {
            s.rise = other;
            s.minimum = s.corner[1].y;
            s.maximum = s.corner[3].y;
        } else {
            s.minimum = s.corner[0].y;
            s.maximum = s.corner[2].y;
        }
        s.slope = s.rise / heightMapSpacing;
        if (-1.72f >= s.slope) {
            s.relativeY = point->y - s.maximum;
            s.edge = s.relativeY * heightMapSpacing / s.rise + s.corner[2].z;
            crossing->z = s.edge;
            s.direction.z = -1.0f;
            s.result |= EdgeZ;
            s.result |= EdgeZ;
            if (point->z >= s.edge)
                s.result |= InsideEdgeZ;
        } else {
            s.rise = s.corner[2].y - s.corner[0].y;
            other = s.corner[3].y - s.corner[1].y;
            if (s.rise > other) {
                s.rise = other;
                s.minimum = s.corner[3].y;
                s.maximum = s.corner[1].y;
            } else {
                s.minimum = s.corner[2].y;
                s.maximum = s.corner[0].y;
            }
            s.slope = s.rise / heightMapSpacing;
            if (-1.72f >= s.slope) {
                s.relativeY = point->y - s.maximum;
                s.edge = -heightMapSpacing * s.relativeY / s.rise + s.corner[0].z;
                crossing->z = s.edge;
                s.direction.z = 1.0f;
                s.result |= EdgeZ;
                s.result |= EdgeZ;
                if (s.edge >= point->z)
                    s.result |= InsideEdgeZ;
            }
        }
    }
    if (s.result)
        normalizeIntoXYZ(normal, &s.direction);
    return s.result;
}
