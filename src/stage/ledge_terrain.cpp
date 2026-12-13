#include "ledge.h"
#include "terrain.h"

int ledgeCell(Vec4 *position, LedgeCell *cell, float height)
{
    struct {
        float riseX;
        Vec4 a, b, c;
        float riseZ;
    } s;
    cell->sides = 0;
    cell->x = position->x;
    cell->z = position->z;
    if (!terrainTriangle(position, &s.a, &s.b, &s.c))
        return cell->sides;
    s.riseX = s.a.y - s.b.y;
    s.riseZ = s.a.y - s.c.y;
    cell->top = cell->bottom = FLOAT_COMPONENT(s.a.y);
    if (cell->top > s.b.y)
        cell->top = FLOAT_COMPONENT(s.b.y);
    else if (s.b.y > cell->bottom)
        cell->bottom = FLOAT_COMPONENT(s.b.y);
    if (cell->top > s.c.y)
        cell->top = FLOAT_COMPONENT(s.c.y);
    else if (s.c.y > cell->bottom)
        cell->bottom = FLOAT_COMPONENT(s.c.y);
    if (s.riseX > height) {
        cell->sides |= 1;
        cell->x = FLOAT_COMPONENT(s.a.x);
    } else if (-height > s.riseX) {
        cell->sides |= 2;
        cell->x = FLOAT_COMPONENT(s.b.x);
    }
    if (s.riseZ > height) {
        cell->sides |= 4;
        cell->z = FLOAT_COMPONENT(s.a.z);
    } else if (-height > s.riseZ) {
        cell->sides |= 8;
        cell->z = FLOAT_COMPONENT(s.c.z);
    }
    return cell->sides;
}

// Folded with the two XYZ copies used by the math API conversions.
void copyXYZ(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int findTerrainLedge(Actor *actor, Vec4 *delta)
{
    LedgeGrab *hang = &actor->ledge;
    Vec4 origin;
    int found;
    copyXYZ(&origin, &actor->position);
    origin.y += delta->y;
    if (delta->x >= delta->z) {
        found = checkLedgeX(actor, &origin, delta->x);
        if (found)
            return found != LedgeObstructed;
        found = checkLedgeZ(actor, &origin, delta->z);
        if (found)
            return found != LedgeObstructed;
    } else {
        found = checkLedgeZ(actor, &origin, delta->z);
        if (found)
            return found != LedgeObstructed;
        found = checkLedgeX(actor, &origin, delta->x);
        if (found)
            return found != LedgeObstructed;
    }
    return 0;
}
