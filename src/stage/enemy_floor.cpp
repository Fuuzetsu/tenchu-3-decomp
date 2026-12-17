#include "enemy_behavior.h"
#include "terrain.h"

float floorHeightAhead(Actor *actor, float distance)
{
    CollisionBody body;
    Vec4 drop = {0, 1150, 0, 1};
    CollisionResult hit;
    Vec4 ahead = {0, 0, 0, 1};
    ahead.x = -sine(actor->lighting.rotation.y) * distance;
    ahead.z = -cosine(actor->lighting.rotation.y) * distance;
    addDisplacement(&ahead, &ahead, &actor->position);
    copyVector(&body.position, &ahead);
    body.position.y -= 330.0f;
    if (traceBody(&body, &drop, &hit, 0x20000, 0) && hit.count)
        return hit.point.y;
    return terrainHeight(&body.position);
}

int fallZoneAhead(Actor *actor, float distance)
{
    Vec4 ahead = {0, 0, 0, 1};
    int layer = actor->areaLayer;
    ahead.x = -sine(actor->lighting.rotation.y) * distance;
    ahead.z = -cosine(actor->lighting.rotation.y) * distance;
    addDisplacement(&ahead, &ahead, &actor->position);
    ahead.y = floorHeightAhead(actor, distance);
    layer = enemyAreaLayer(&ahead, layer);
    if (inFallZone(&ahead, layer))
        return 1;
    return 0;
}
