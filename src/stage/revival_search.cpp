#include "revival.h"

// Search once per frame. An early success still spends the remaining
// attempts waiting before the actor can reappear.
int searchRevivalRing(Actor *actor)
{
    ActorRevival *search = &actor->revival;
    switch (actor->phaseFrame) {
    case 0:
        copyVector(&search->destination, &actor->stagePosition);
        search->angle = wrapAngle(randomBelow(8) * 0.7853982f);
        search->attempt = 0;
        actor->phaseFrame = 1;
    case 1:
        if (tryRevivalPoint(actor, 200.0f)) {
            ++search->attempt;
            actor->phaseFrame = 2;
            break;
        }
        search->angle = wrapAngle(search->angle + 0.7853982f);
        if (++search->attempt >= 8) {
            copyVector(&search->destination, &actor->stagePosition);
            actor->phaseFrame = 3;
        }
        break;
    case 2:
        if (++search->attempt < 8)
            break;
        actor->phaseFrame = 3;
    case 3:
        return 1;
    }
    return 0;
}

int searchNearAttacker(Actor *actor)
{
    ActorRevival *probe = &actor->revival;
    float angles[] = {0.0f, 1.5707964f, -1.5707964f, 3.1415927f, -0.3926991f, 0.3926991f};
    switch (actor->phaseFrame) {
    case 0:
        copyVector(&probe->destination, &actor->stagePosition);
        probe->attempt = 0;
        actor->phaseFrame = 1;
    case 1:
        probe->angle = wrapAngle(probe->heading + angles[probe->attempt]);
        if (tryRevivalPoint(actor, 200.0f)) {
            actor->phaseFrame = 2;
            break;
        }
        if (++probe->attempt >= 6) {
            copyVector(&probe->destination, &actor->stagePosition);
            actor->phaseFrame = 3;
        }
        break;
    case 2:
        if (++probe->attempt < 6)
            break;
        actor->phaseFrame = 3;
    case 3:
        return 1;
    }
    return 0;
}
