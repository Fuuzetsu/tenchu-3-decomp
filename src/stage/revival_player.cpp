#include "revival.h"
#include "stage_control.h"
#include "game_state.h"

void requestMode12Action(Actor *actor)
{
    if (getGameMode() == 12)
        actor->requests |= 65;
}

void updateRevivingPlayer(void *data)
{
    Actor *actor = (Actor *)data;
    actor->previousPosition.x = actor->stagePosition.x;
    actor->previousPosition.y = actor->stagePosition.y;
    actor->previousPosition.z = actor->stagePosition.z;
    actor->previousPosition.w = actor->stagePosition.w;
    requestMode12Action(actor);
    updateActorTimers(actor);
    actor->updateAction(actor);
    updateActorAnimation(actor);
    if (!(actor->stateFlags & StateConcealed)) {
        actor->lighting.position.w = 1.0f;
        updateActorLights(actor);
        drawActorModel(&actor->lighting, 2);
    }
    setBodyTransform(actor, &actor->stagePosition, &actor->lighting.rotation);
    if (!actor->playerIndex)
        updateStage(actor);
    if (inLightVolume(&actor->position))
        actor->combatFlags |= 0x200;
    else
        actor->combatFlags &= ~0x200;
}

void redrawRevivingPlayer(void *data)
{
    Actor *actor = (Actor *)data;
    if (!(actor->stateFlags & StateConcealed)) {
        actor->lighting.position.w = 1.0f;
        updateActorLights(actor);
        drawActorModel(&actor->lighting, 2);
    }
    if (!actor->playerIndex)
        updateStage(actor);
}
