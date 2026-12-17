#include "defeat.h"
#include "enemy.h"

void stageDefeatAction(Actor *actor)
{
    switch (actor->stageResponse) {
    case 2:
        actor->updateAction = removeDefeatedActor;
        removeDefeatedActor(actor);
    }
}

void removeDefeatedActor(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= 0x82002880;
        actor->flags &= ~0xa0000;
        detachActor(actor);
        if (actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->combatFlags |= ForceInactiveArea;
        detachActor(actor);
        if (actor->health >= 1.0f) {
            actor->shotSubject = actor;
            actor->lastAttacker = actor;
            actor->shotTarget = actor;
        }
        actor->previousHealth = actor->health;
        actor->health = 0;
        if (isPlayerActor(actor)) {
            healthBeforeChange[actor->playerIndex] = healthAfterChange[actor->playerIndex];
            healthAfterChange[actor->playerIndex] = 0;
        } else {
            displayActorHealth(actor, 0, 1, actorEffect(actor) ? 1 : 0);
        }
        actor->alertState = 16;
        actor->targetDistance = 10000000;
        actor->lighting.flags |= 0x80;
        clearAttachmentHighlight(actor->attachment);
        actor->stateFlags = 0x8000;
        ++actor->phase;
    }
}
