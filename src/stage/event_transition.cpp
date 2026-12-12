#include "continue.h"
#include "linkage.h"
#include "stage.h"
#include "stage_transition.h"

DATA_SECTION unsigned short areaFadeFrames = 0;
DATA_SECTION unsigned short areaChangeIndex = 0;

int beginAreaTransition(int frames, unsigned short index, unsigned short flags)
{
    if (eventEligibility(playerActors[0]) != 1)
        return 0;
    if (actorBusy(playerActors[0]))
        return 0;
    if (!(missionFlags & ReplaceStageAreas)) {
        startFade(frames, ToBlack);
        missionFlags |= ReplaceStageAreas;
        areaFadeFrames = (unsigned short)frames;
        stageEventFlags |= flags;
        areaChangeIndex = index;
        setPlayerControlLock(1);
        timerFlags |= 1;
        gameFlags |= 0x1000000;
        return 1;
    }
    return 0;
}

int stage2DefeatPending()
{
    Actor *actor = 0, *attacker = 0;
    int i = 0;
    do {
        actor = stageActors.actors[8 + i];
        if (actor) {
            // Logical negation precedes the mask in the original test.
            if ((int)!actor->flags & ActorReady)
                continue;
            if (actor->health < 1.0f) {
                attacker = actor->lastAttacker;
                if (!attacker)
                    return 1;
                if ((attacker->category >= 1 && attacker->category <= 4) ||
                    attacker->lighting.modelId == 71)
                    return 1;
            }
        }
    } while (++i < 6);
    return 0;
}
