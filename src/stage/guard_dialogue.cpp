#include "guard_dialogue.h"
#include "linkage.h"
#include "stage_resources.h"

DATA_SECTION GuardDialogue guardDialogues[2][6] = {
    {
        {25, {242, 159, 165, 196}, {3844, 3852, 3845, 3853}},
        {26, {156, 124, 145, 213}, {3848, 3856, 3849, 3857}},
        {29, {181, 141, 153, 205}, {3846, 3854, 3847, 3855}},
        {23, {153, 120, 183, 197}, {3850, 3858, 3851, 3859}},
        {75, {96, 156, 156, 126}, {3980, 3981, 3982, 3983}},
        {33, {144, 222, 132, 186}, {3984, 3985, 3986, 3987}}
    },
    {
        {25, {156, 124, 145, 213}, {3848, 3856, 3849, 3857}},
        {23, {242, 159, 165, 196}, {3844, 3852, 3845, 3853}},
        {29, {153, 120, 183, 197}, {3850, 3858, 3851, 3859}},
        {23, {181, 141, 153, 205}, {3846, 3854, 3847, 3855}},
        {75, {108, 96, 132, 114}, {3988, 3989, 3990, 3991}},
        {76, {90, 222, 156, 192}, {3992, 3993, 3994, 3995}}
    }
};

int guardDialogueIndex()
{
    switch (currentStage) {
    case 0:
        if (stageLayout) return 2;
        return 3;
    case 1:
        if (stageLayout) return 0;
        return -1;
    case 2:
        if (stageLayout) return -1;
        return 1;
    case 3:
        if (stageLayout) return 1;
        return 0;
    case 4:
        if (stageLayout) return 3;
        return 2;
    case 29:
        if (stageLayout) return 4;
        return 4;
    case 30:
        if (stageLayout) return 5;
        return 5;
    }
    return -1;
}

unsigned interruptGuardDialogue(Actor *actor)
{
    GuardDialogue *line = 0;
    int index = 0;
    index = guardDialogueIndex();
    if (index < 0)
        return 0;
    line = &guardDialogues[stageLayout][index];
    switchEnemyBehavior(actor, -1, line->resumeBehavior);
    stageActors.hitFlags |= 4;
    actor->enemyMode = 0;
    if (actor->enemyScripts && actor->enemyScripts[0])
        actor->combatFlags |= HasPatrol;
    actor->lighting.motionFlags &= ~1;
    actor->behaviorPhase = 0;
    return 0;
}

unsigned interruptSceneryDialogue(Actor *actor)
{
    int behavior;
    if (actor->type->character != 46)
        behavior = 25;
    else
        behavior = 23;
    switchEnemyBehavior(actor, -1, behavior);
    stageActors.hitFlags |= 4;
    actor->enemyMode = 0;
    if (actor->enemyScripts && actor->enemyScripts[0])
        actor->combatFlags |= HasPatrol;
    actor->behaviorPhase = 0;
    actor->lighting.motionFlags &= ~1;
    return 0;
}

unsigned interruptIdleGuard(Actor *actor)
{
    switchEnemyBehavior(actor, -1, 23);
    actor->group = 16;
    stageActors.hitFlags |= 1;
    actor->enemyMode = 0;
    if (actor->enemyScripts && actor->enemyScripts[0])
        actor->combatFlags |= HasPatrol;
    return 0;
}
