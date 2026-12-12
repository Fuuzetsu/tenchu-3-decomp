#include "stage.h"

int actorSightBlocked(Actor *actor, Actor *target, int mode)
{
    struct {
        Vec4 end;
        unsigned mask;
        Vec4 delta;
        int blocked;
        CollisionResult hit;
        Vec4 saved;
    } s;

    s.mask = 0x840000;
    s.blocked = 0;
    copyVector(&s.saved, &actor->position);
    switch (mode) {
    default:
        copyVector(&actor->position, &actor->stagePosition);
        actor->position.y -= 60.0f;
        jointPosition(&s.end, &target->lighting, 1);
        subtractVector(&s.delta, &s.end, &actor->position);
        break;
    case 2:
        jointPosition(&actor->position, &actor->lighting, 1);
        jointPosition(&s.end, &target->lighting, 1);
        subtractVector(&s.delta, &s.end, &actor->position);
        s.mask |= 0x20000;
        break;
    case 3:
    case 4:
        if (actor->stagePosition.y > target->stagePosition.y - 60.0f) {
            jointPosition(&actor->position, &actor->lighting, 1);
            jointPosition(&s.end, &target->lighting, 1);
            s.end.y += actor->type->height * 0.9f;
            subtractVector(&s.delta, &s.end, &actor->position);
        } else {
            // First check clearance above the target, then trace between joints.
            copyVector(&actor->position, &target->position);
            actor->position.y += target->type->height * 0.5f;
            zeroVector(&s.delta);
            s.delta.y += target->type->height * 0.5f + actor->type->height * 0.5f;
            if (traceStageLine(actor, &s.delta, &s.hit, s.mask, 0) && s.hit.count) {
                copyVector(&actor->position, &s.saved);
                return 1;
            }
            jointPosition(&actor->position, &actor->lighting, 1);
            jointPosition(&s.end, &target->lighting, 1);
            subtractVector(&s.delta, &s.end, &actor->position);
            s.mask |= 0x20000;
        }
        break;
    case 5:
        copyVector(&actor->position, &actor->stagePosition);
        actor->position.y -= 60.0f;
        jointPosition(&s.end, &target->lighting, 1);
        s.end.y += actor->type->height;
        subtractVector(&s.delta, &s.end, &actor->position);
        break;
    }
    if (traceStageLine(actor, &s.delta, &s.hit, s.mask, 0) && s.hit.count)
        s.blocked = 1;
    copyVector(&actor->position, &s.saved);
    return s.blocked;
}
