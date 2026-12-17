#include "enemy_behavior.h"
#include "linkage.h"
#include "results.h"

DATA_SECTION unsigned short spottingDigits[3][3] = {
    {1, 4, 8}, {2, 5, 9}, {3, 6, 0}
};

void setEnemyAlert(Actor *actor, int level)
{
    actor->alertState = level;
    if (!(missionFlags & 2) && level == 8 && actor->category >= 1000) {
        ++missionStats[0].timesSpotted;
        if (selectSpottingReaction(actor))
            actor->combatFlags |= 1;
    }
}

int selectSpottingReaction(Actor *actor)
{
    int group = 0;
    ActorAnimation *anim;
    if (actor->combatFlags & 1)
        return 0;
    if (!(actor->combatFlags & TargetVisible))
        return 0;
    anim = &actor->animations[223];
    if (anim->offset != 25) {
        // The retail selector always uses the first group.
        unsigned short digit = missionStats[0].timesSpotted % 10;
        if (digit == spottingDigits[group][0] || digit == spottingDigits[group][1] ||
            digit == spottingDigits[group][2])
            return 1;
    }
    return 0;
}
