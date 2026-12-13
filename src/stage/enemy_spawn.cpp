#include "enemy.h"

extern "C" void *memset(void *dest, int value, unsigned size);
extern "C" int sprintf(char *out, const char *format, ...);

short rollFunds(int item)
{
    short amount = 0;
    int roll = randomBelow(100);
    switch (item) {
    case ItemCodeBase + 56:
        if (roll < 40)
            amount = 0;
        else if (roll < 70)
            amount = 5;
        else if (roll < 90)
            amount = 10;
        else
            amount = 30;
        break;
    case ItemCodeBase + 57:
        if (roll < 50)
            amount = 100;
        else if (roll < 80)
            amount = 150;
        else if (roll < 95)
            amount = 200;
        else
            amount = 300;
    }
    return amount;
}

void giveActorFunds(Actor *actor, int item)
{
    actor->funds += rollFunds(item);
}

#define CREATE_ENEMY()                                                                \
    sprintf(debugText, "ENE%02x", stageActors.count);                                 \
    actor = (Actor *)createTask(updateEnemy, 9100, sizeof(Actor), debugText);         \
    actor->actorIndex = stageActors.count;                                            \
    actor->phase = 1;                                                                 \
    actor->phaseFrame = 0;                                                            \
    actor->enemyDelay = (short)(randomBelow(40) + 10);                                \
    actor->flags = 0;                                                                 \
    actor->combatFlags = 0

#define REGISTER_ENEMY()                                                              \
    actor->enemyUpdate = runEnemy;                                                    \
    actor->enemyAlternate = drawEnemy;                                                \
    stageActors.actors[stageActors.count] = actor;                                    \
    ++stageActors.count;                                                              \
    ++stageActors.activeEnemies

// Event spawns bypass phase zero. The placement selection here is a
// strict subset of stageEnemyPlacements, with no fallback pointer.
int spawnPlacedEnemy(int index)
{
    Actor *actor = 0;
    EnemyPlacement *placement = 0;
    int slot;
    unsigned short item;
    if (stageActors.count >= 128)
        return 0;
    CREATE_ENEMY();
    switch (currentStage) {
    default:
        break;
    case 0: case 1: case 2: case 3: case 4:
    case 5: case 6: case 7: case 8: case 9:
        placement = &enemyBank.placements[index];
        break;
    case 12: placement = &stage12Enemies[index]; break;
    case 13: placement = &stage13Enemies[index]; break;
    case 14: placement = &stage14Enemies[index]; break;
    case 15: placement = &stage15Enemies[index]; break;
    case 16: placement = &stage16Enemies[index]; break;
    case 21: placement = &stage21Enemies[index]; break;
    case 22: placement = &stage22Enemies[index]; break;
    case 23: placement = &stage23Enemies[index]; break;
    case 24: placement = &stage24Enemies[index]; break;
    case 25: placement = &stage25Enemies[index];
    }
    if (!placement->id) {
        stageActors.actors[actor->actorIndex] = 0;
        --stageActors.activeEnemies;
        destroyTask(actor);
        return 1;
    }
    actor->type = actorTypes[placement->type];
    actor->animations = actor->type->animations;
    actor->actionBlends = actor->type->actionBlends;
    actor->enemyId = placement->id;
    actor->enemyVariant = placement->variant;
    actor->enemyMode = placement->mode;
    actor->alertState = 0;
    actor->viewHeading = placement->heading * 0.017453292f;
    actor->scriptIndex = 0;
    actor->hitFlags = 0;
    actor->homeRadiusSquared = placement->radius * placement->radius;
    setOrigin(&actor->homePosition);
    actor->homePosition.x = placement->homeX * 10.0f;
    actor->homePosition.z = placement->homeZ * 10.0f;
    actor->homePosition.y = placement->position.y;
    zeroVector(&actor->lighting.rotation);
    copyVector(&actor->stagePosition, &placement->position);
    actor->stagePosition.w = 1.0f;
    copyVector(&actor->anchorA, &actor->stagePosition);
    copyVector(&actor->anchorB, &actor->stagePosition);
#define PLACEMENT (*placement)
#include "enemy_setup.inl"
#undef PLACEMENT
    REGISTER_ENEMY();
    return 1;
}

int spawnEnemy(int type, unsigned short id, float heading, const Vec4 *position)
{
    Actor *actor;
    if (stageActors.count >= 128)
        return 0;
    CREATE_ENEMY();
    actor->type = actorTypes[type];
    actor->animations = actor->type->animations;
    actor->actionBlends = actor->type->actionBlends;
    actor->enemyId = id;
    actor->enemyMode = 0;
    actor->enemyVariant = 0;
    actor->alertState = 0;
    actor->hitFlags = 0;
    zeroVector(&actor->lighting.rotation);
    copyVector(&actor->stagePosition, position);
    actor->stagePosition.w = 1.0f;
    copyVector(&actor->anchorA, &actor->stagePosition);
    copyVector(&actor->anchorB, &actor->stagePosition);
    actor->viewHeading = heading;
    actor->lighting.rotation.y = heading;
    actor->unknown3b0 = 0.0f;
    actor->unknown3ac = 0.0f;
    actor->enemyScripts = 0;
    actor->enemyFlags = 0;
    actor->funds = 0;
    memset(&actor->bag, 0, sizeof(Loadout));
    actor->enemyGroup = 0;
    REGISTER_ENEMY();
    return 1;
}
