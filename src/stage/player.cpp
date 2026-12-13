#include "character.h"
#include "player_camera.h"
#include "linkage.h"

extern "C" void *memcpy(void *dest, const void *source, unsigned size);
extern "C" void *memset(void *dest, int value, unsigned size);

void createOniEffects(ModelLighting *model, float *health);
void createOniAura(ModelLighting *model);
void createEyeEffect(ModelLighting *model, float *health);
void createArmEffect(ModelLighting *model, float *health);

void startPlayerEffects(Actor *actor)
{
    switch (actor->lighting.modelId) {
    case 17:
        createOniEffects(&actor->lighting, &actor->health);
        createOniAura(&actor->lighting);
        break;
    case 20:
        actor->lighting.renderFlags |= 0x1000;
        break;
    case 31:
        createEyeEffect(&actor->lighting, &actor->health);
        createArmEffect(&actor->lighting, &actor->health);
        break;
    }
}

void releasePlayer(void *task)
{
    Actor *actor = (Actor *)task;
    switch (actor->phase) {
    case 0:
        memcpy(&loadouts[actor->playerIndex], &actor->bag, sizeof(Loadout));
        switch (actor->bag.equipped) {
        case ItemCodeBase + 32:
        case ItemCodeBase + 34:
        case ItemCodeBase + 35:
        case ItemCodeBase + 36:
        case ItemCodeBase + 37:
        case ItemCodeBase + 38:
        case ItemCodeBase + 39:
        case ItemCodeBase + 40:
        case ItemCodeBase + 47:
            if (!inventories[actor->playerIndex].stock[actor->bag.equipped - ItemCodeBase].count)
                addStock(actor->playerIndex, actor->bag.equipped, 1);
            break;
        }
        if (actor->statusFlags & 1)
            addStock(actor->playerIndex, ItemCodeBase + 21, 1);
        ++actor->phase;
        break;
    case 1:
        actor->flags |= ActorRemoved;
        releaseActorModel(&actor->lighting);
        destroyTask(actor);
        playerActors[actor->playerIndex] = 0;
        break;
    }
}

int activateActor(Actor *actor)
{
    if (actor->flags & ActorReady) {
        actor->flags |= ActorActive;
        return 1;
    }
    return 0;
}

Actor *createPlayer(unsigned char player, short type)
{
    Actor *actor = (Actor *)createTask(loadPlayer, 100, sizeof(Actor), "PLAYER");
    actor->phaseFrame = 0;
    actor->phase = 0;
    actor->playerIndex = player;
    actor->type = actorTypes[type];
    actor->animations = actor->type->animations;
    actor->actionBlends = actor->type->actionBlends;
    actor->requests = 0;
    return actor;
}

void removePlayer(Actor *actor)
{
    actor->update = releasePlayer;
    actor->alternate = releasePlayer;
    actor->phase = 0;
    detachActor(actor);
    if (playerCameras[actor->playerIndex]) {
        destroyTask(playerCameras[actor->playerIndex]);
        playerCameras[actor->playerIndex] = 0;
    }
}

void clearActiveSkills()
{
    memset(&activeSkills[0], 0, sizeof(activeSkills[0]));
    memset(&activeSkills[1], 0, sizeof(activeSkills[1]));
}

DATA_SECTION Actor *playerActors[2] = {};
DATA_SECTION float healthBeforeChange[2] = {};
DATA_SECTION float healthAfterChange[2] = {};

void restoreHealth(unsigned short player)
{
    // The original check admits slot 2, which aliases the next task pointer.
    if (player > 2)
        return;
    Actor *actor = playerActors[player];
    if (actor && actor->health >= 1.0f) {
        actor->previousHealth = actor->health;
        actor->health = actor->maxHealth;
        healthBeforeChange[actor->playerIndex] = actor->previousHealth;
        healthAfterChange[actor->playerIndex] = actor->maxHealth;
    }
}
