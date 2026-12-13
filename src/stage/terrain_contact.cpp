#include "light_patch.h"
#include "stage_maps.h"
#include "terrain.h"

// A corner isolated by two steep edges selects the projection plane.
// Keep the normal untouched for ordinary ground and missing map cells.
float terrainContactHeight(const Vec4 *point, Vec4 *normal, int *steep, unsigned char *material)
{
    struct {
        Vec4 second, first, sample;
        float maxY, rise;
        Vec4 *plane[4];
        float minY, limit;
        Vec4 corner[4];
    } s;
    *steep = 0;
    copyVector(&s.sample, point);
    if (!terrainQuadMaterial(&s.sample, s.corner, material))
        return 1.0f;
    s.rise = -heightMapSpacing * -1.72f;
    s.limit = s.rise > 60.0f ? -s.rise : -60.0f;
    s.minY = s.maxY = FLOAT_COMPONENT(s.corner[0].y);
    if (s.minY > s.corner[1].y)
        s.minY = FLOAT_COMPONENT(s.corner[1].y);
    else if (s.corner[1].y > s.maxY)
        s.maxY = FLOAT_COMPONENT(s.corner[1].y);
    if (s.minY > s.corner[2].y)
        s.minY = FLOAT_COMPONENT(s.corner[2].y);
    else if (s.corner[2].y > s.maxY)
        s.maxY = FLOAT_COMPONENT(s.corner[2].y);
    if (s.minY > s.corner[3].y)
        s.minY = FLOAT_COMPONENT(s.corner[3].y);
    else if (s.corner[3].y > s.maxY)
        s.maxY = FLOAT_COMPONENT(s.corner[3].y);

    s.plane[0] = &s.corner[0];
    s.plane[1] = &s.corner[1];
    s.plane[2] = &s.corner[2];
    if (s.sample.y >= s.minY && s.limit > s.minY - s.maxY) {
        *steep = 1;
        if (absoluteValue(s.corner[0].y - s.corner[1].y) > s.rise &&
            absoluteValue(s.corner[3].y - s.corner[1].y) > s.rise) {
            s.plane[0] = &s.corner[1];
            s.plane[1] = &s.corner[0];
            s.plane[2] = &s.corner[3];
        } else if (absoluteValue(s.corner[0].y - s.corner[2].y) > s.rise &&
                   absoluteValue(s.corner[3].y - s.corner[2].y) > s.rise) {
            s.plane[0] = &s.corner[2];
            s.plane[1] = &s.corner[0];
            s.plane[2] = &s.corner[3];
        } else if (absoluteValue(s.corner[1].y - s.corner[3].y) > s.rise &&
                   absoluteValue(s.corner[2].y - s.corner[3].y) > s.rise) {
            s.plane[0] = &s.corner[3];
            s.plane[1] = &s.corner[1];
            s.plane[2] = &s.corner[2];
        }
        subtractVector(&s.first, s.plane[0], s.plane[1]);
        subtractVector(&s.second, s.plane[2], s.plane[1]);
        crossXYZ(normal, &s.first, &s.second);
        if (normal->y > 0.0f)
            scaleXYZInPlace(normal, -1.0f);
        normalizeXYZ(normal);
    }
    projectHeight(&s.sample, s.plane[0], s.plane[1], s.plane[2]);
    if (s.sample.y > s.maxY)
        s.sample.y = FLOAT_COMPONENT(s.maxY);
    else if (s.minY > s.sample.y)
        s.sample.y = FLOAT_COMPONENT(s.minY);
    return s.sample.y;
}
