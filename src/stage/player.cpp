#include "linkage.h"
#include "stage.h"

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
