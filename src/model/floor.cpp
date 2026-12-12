#include "collision.h"
#include "model_motion.h"
#include "terrain.h"

float modelFloorHeight(const Vec4 *position, float offset)
{
    Vec4 cast;
    CollisionResult impact;
    CollisionBody probe;
    float floorHeight = 0.0f;
    setOrigin(&cast);
    cast.y = 0.0f - position->y + 10.0f;
    copyVector(&probe.position, position);
    probe.position.y -= offset;
    probe.radius = probe.height = probe.segmentRadius = 0.0f;
    if (traceStageLine(&probe, &cast, &impact, 0x20000, 0)) {
        if (impact.count)
            floorHeight = impact.point.y;
    } else {
        floorHeight = terrainHeight(position);
        if (floorHeight >= position->y && floorHeight <= 0.0f) {
            // Keep a terrain surface between the probe origin and zero.
        } else {
            floorHeight = 10.0f;
        }
    }
    return floorHeight;
}
