#include "ledge.h"
#include "stage_maps.h"
#include "terrain.h"

int checkLedgeX(Actor *actor, Vec4 *position, float delta)
{
    struct {
        float savedX, top;
        LedgeGrab *grab;
        float limit;
        Vec4 edge;
        float height;
        LedgeCell across;
        float floor;
        Vec4 neighbor;
        int sides, farSides;
        unsigned char pad[3], surface;
    } s;
    LedgeCell edge;
    Vec4 topPoint;

    s.grab = &actor->ledge;
    s.limit = position->x + delta;
    s.height = isPlayerActor(actor) ? 200.0f : 200.0f;
#define CHECK_X
#define AXIS x
    if (delta > 0.0f) {
#define SIDE 1
#define HEADING -1.5707964f
#include "ledge_axis.inl"
#undef SIDE
#undef HEADING
    } else if (0.0f > delta) {
#define NEGATIVE
#define SIDE 2
#define HEADING 1.5707964f
#include "ledge_axis.inl"
#undef NEGATIVE
#undef SIDE
#undef HEADING
    }
#undef AXIS
#undef CHECK_X
    return NoLedge;
}

int checkLedgeZ(Actor *actor, Vec4 *position, float delta)
{
    struct {
        Vec4 landing;
        float limit;
        LedgeCell cell;
        float top;
        LedgeGrab *grab;
        Vec4 edge;
        float savedZ, height;
        LedgeCell across;
        float floor;
        Vec4 neighbor;
        int sides;
        unsigned char pad[3], surface;
    } s;

    s.grab = &actor->ledge;
    s.limit = position->z + delta;
    s.height = isPlayerActor(actor) ? 200.0f : 200.0f;
#define AXIS z
    if (delta > 0.0f) {
#define SIDE 8
#define HEADING 3.1415927f
#include "ledge_axis.inl"
#undef SIDE
#undef HEADING
    } else if (0.0f > delta) {
#define NEGATIVE
#define SIDE 4
#define HEADING 0.0f
#include "ledge_axis.inl"
#undef NEGATIVE
#undef SIDE
#undef HEADING
    }
#undef AXIS
    return NoLedge;
}
