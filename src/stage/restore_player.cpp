#include "camera_control.h"
#include "continue.h"
#include "linkage.h"
#include "model_motion.h"
#include "pause.h"
#include "results.h"

DATA_SECTION unsigned stageEffectFlags = 0;

void setPlayerControlLock(int locked)
{
    if (locked == 1) {
        controlLocks |= 9;
        stageActors.playerLockFlags |= 1;
    } else {
        controlLocks &= ~9;
        stageActors.playerLockFlags &= ~1;
    }
}

void restorePlayer(Actor *player)
{
    player->previousHealth = healthAfterChange[player->playerIndex];
    healthAfterChange[player->playerIndex] = 100.0f;
    player->health = healthAfterChange[player->playerIndex];
    healthBeforeChange[player->playerIndex] = healthAfterChange[player->playerIndex];
    player->lighting.motionFlags &= ~FixedTransform;
    reattachActor(player);
    player->collisionFlags = 0;
    player->bodyType = 2;
    playActorAnimation(player, 0, 0);
    setActorAction(player, 0);
    player->lighting.motionFlags &= ~HoldFinalFrame;
    player->combatFlags &= ~0x40;
    player->flags &= ~ActorInEvent;
    stageActors.playerEventFlags &= ~4;
    player->stageResponse = 0;
    player->combatFlags &= ~0x10000000;
    player->stateFlags &= ~0x8000;
    player->flags &= ~0x40000;
    player->combatFlags &= ~0x1000;
    player->lighting.flags &= ~0x80;
    player->changeFlags &= ~4;
    player->lighting.renderFlags &= ~0x400;
    player->unknown586 = 0;
    clearActorEffect(player);
    player->appearanceTimer = 0;
    setPlayerControlLock(0);
    stageEffectFlags &= ~0x40000000;
    stageEffectFlags &= ~0x38000000;
    endCameraEvent(0);
    missionStats[player->playerIndex].stealthGauge = 0;
    missionStats[player->playerIndex].displayedGauge = 0;
    restoreCheckpoint();
    controlLocks &= ~8;
}
