#include "body_list.h"
#include "enemy.h"
#include "linkage.h"
#include "stage_resources.h"

extern "C" void *memset(void *dest, int value, unsigned size);
extern "C" int sprintf(char *out, const char *format, ...);

DATA_SECTION int enemyShutdown = 0;
DATA_SECTION Actor *pendingDefeatSource = 0;
DATA_SECTION int enemyMode = 0;

// These counts control task creation. They can be smaller than the
// corresponding placement tables when later events spawn more actors.
DATA_SECTION short stageEnemyCounts[3][3][10] = {
    {
        {32, 38, 14, 33, 31, 36, 25, 23, 31, 31},
        {26, 33, 14, 37, 30, 34, 25, 21, 28, 32},
        {24, 36, 14, 33, 31, 33, 25, 24, 25, 28},
    },
    {
        {38, 24, 25, 31, 32, 22, 30, 22, 24, 26},
        {31, 24, 21, 35, 32, 23, 28, 22, 30, 29},
        {31, 24, 20, 35, 32, 23, 28, 22, 27, 30},
    },
    {
        {27, 0, 24, 33, 17, 24, 17, 0, 0, 0},
        {24, 0, 22, 35, 17, 25, 19, 0, 0, 0},
        {22, 0, 22, 36, 20, 25, 19, 0, 0, 0},
    },
};

DATA_SECTION short extraEnemyCounts[3][3][2] = {
    {
        {16, 16},
        {17, 16},
        {17, 16},
    },
    {
        {17, 22},
        {18, 22},
        {17, 21},
    },
    {
        {17, 21},
        {17, 22},
        {16, 18},
    },
};

DATA_SECTION short otherEnemyCounts[19] = {
    0, 0, 0, 6, 5, 5, 11, 15, 0, 0, 9, 0, 9, 8, 11, 12, 4, 0, 5
};

void initEnemies()
{
    Actor *current = 0;
    EnemyMaster *control = 0;
    int i, layout, limit;
    memset(&stageActors, 0, sizeof(stageActors));
    i = 1;
    do {
        stageActors.groupActive[i] = 1;
        ++i;
    } while (i < 4);
    stageActors.noiseTime[0] = stageActors.noiseTime[1] =
        stageActors.noiseTime[2] = stageActors.noiseTime[3] = -1;
    control = (EnemyMaster *)createTask(updateEnemyMaster, 9000, sizeof(EnemyMaster), "EneMst");
    control->alternate = idleTask;
    control->frame = 0;
    control->phase = 0;
    pendingDefeatSource = 0;
    if (currentStage <= 9) {
        layout = enemyLayout;
        limit = stageEnemyCounts[stageLayout][layout][currentStage];
    } else if (currentStage >= 29) {
        layout = enemyLayout;
        limit = extraEnemyCounts[stageLayout][layout][currentStage - 29];
    } else {
        limit = otherEnemyCounts[currentStage - 10];
    }
    for (i = 0; i < limit; ++i) {
        sprintf(debugText, "ENE%02x", i);
        current = (Actor *)createTask(updateEnemy, 9100, sizeof(Actor), debugText);
        current->releasePhase = 0;
        current->phaseFrame = 0;
        current->phase = 0;
        current->actorIndex = (unsigned short)i;
        current->enemyDelay = (short)(randomBelow(40) + 10);
        current->flags = 0;
        current->hitFlags = 0;
        current->enemyMode = 0;
        current->enemyVariant = 0;
        current->previousBehavior = 0;
        current->behaviorId = 0;
        current->alertState = 0;
        current->type = 0;
        current->animations = 0;
        current->actionBlends = 0;
        stageActors.actors[stageActors.count] = current;
        ++stageActors.count;
        ++stageActors.activeEnemies;
    }
    enemyShutdown = 0;
    enemyMode = 0;
}

void stopEnemies()
{
    enemyShutdown = 1;
}

void destroyEnemy(Actor *actor)
{
    int index = actor->actorIndex;
    if (!(actor->combatFlags & OutsideActiveArea)) {
        if (!(actor->flags & ActorDetached)) {
            unregisterActor(actor);
            actor->flags |= ActorDetached;
        } else if (actor->alertState == 16 && actor->category < 9000) {
            unregisterFallenActor(actor);
        }
    }
    releaseActorModel(&actor->lighting);
    destroyTask(actor);
    stageActors.actors[index] = 0;
    --stageActors.activeEnemies;
}

void releaseEnemy(void *task)
{
    Actor *actor = (Actor *)task;
    switch (actor->phase) {
    case 0:
        ++actor->phase;
        break;
    case 1:
        destroyEnemy(actor);
        break;
    }
}

void removeAttachedItems(ModelLighting *model);
void removeItemsByCode(int code);

int removeEnemy(Actor *actor)
{
    int entry, side;
    if (actor) {
        removeAttachedItems(&actor->lighting);
        if (actor->flags & ActorReady) {
            if (actor->lighting.modelId == 71)
                stageActors.enemy71Active = 0;
            if (actor->attachment)
                freeAttachment(actor->attachment);
            actor->lighting.renderFlags |= 0x400;
            actor->phase = 0;
            removeItemsByCode(ItemCodeBase + 32);
            removeItemsByCode(ItemCodeBase + 33);
            if (!(actor->combatFlags & OutsideActiveArea)) {
                if (!(actor->flags & ActorDetached)) {
                    unregisterActor(actor);
                    actor->flags |= ActorDetached;
                } else if (actor->alertState == 16 && actor->category < 9000) {
                    unregisterFallenActor(actor);
                }
            }
            if (actor->flags9c)
                stageActors.unknown2ce = 0;
            actor->update = releaseEnemy;
            actor->alternate = 0;
            side = 0;
            do {
                entry = 0;
                do {
                    if (!stageActors.nearbyEnemies[side][entry])
                        continue;
                    if (actor->actorIndex == stageActors.nearbyEnemies[side][entry]->actorIndex) {
                        stageActors.nearbyEnemies[side][entry] = 0;
                        break;
                    }
                } while (++entry < 3);
            } while (++side < 2);
            entry = 0;
            do {
                if (stageActors.actors[entry] == actor) {
                    stageActors.actors[entry] = 0;
                    break;
                }
            } while (++entry < stageActors.count);
            return 1;
        }
    }
    return 0;
}
