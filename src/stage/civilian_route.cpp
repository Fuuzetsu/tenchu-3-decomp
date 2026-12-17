#include "civilian.h"
#include "linkage.h"

DATA_SECTION Vec4 civilianRoute[8] = {
    {6230, -502, -2740, 1}, {4720, -502, -2740, 1},
    {4720, -502, -2170, 1}, {1360, -502, -2170, 1},
    {1360, -502, -3300, 1}, {3300, -805, -3300, 1},
    {3300, -805, -4840, 1}, {1300, -502, -4840, 1}
};

unsigned followCivilianRoute(Actor *actor)
{
    Actor *lead = 0;
    Actor *playerB = 0;
    Actor *nearest;  // Reserved stack slot, never populated by this route.
    unsigned buttons = 0;
    (void)&nearest;
    if (playerActors[0])
        lead = playerActors[0];
    if (playerActors[1])
        playerB = playerActors[1];
    if (!lead && !playerB)
        return 0;

    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->behaviorPhase) {
        case 0:
            actor->behaviorTimer = 0;
            ++actor->behaviorPhase;
        case 1: {
            float dist, heading;
            dist = horizontalDistanceSquared(&civilianRoute[actor->commandIndex], &actor->position);
            if (dist < 2025.0f) {
                ++actor->commandIndex;
                if (actor->commandIndex >= 8)
                    actor->behaviorPhase = 100;
                break;
            }
            buttons = Up;
            heading = headingTo(&civilianRoute[actor->commandIndex], &actor->position);
            if (absoluteValue(actor->lighting.rotation.y - heading) > 0.08726647f) {
                if (turnInput(actor, heading) & Right)
                    buttons |= Right;
                else
                    buttons |= Left;
            }
            break;
        }
        case 10:
            if (!(actor->flags & AnimationEnded))
                break;
            playActorAnimation(actor, 12, 10);
            actor->behaviorPhase = 1;
        }
    }
    return buttons;
}
