#include "actor_events.h"
#include "audio.h"
#include "body_list.h"
#include "enemy_behavior.h"
#include "fire_breath.h"
#include "gatotu.h"
#include "kim_to.h"
#include "linkage.h"
#include "poison_effect.h"
#include "siki_trail.h"

void clearEnemyModelEffect(Actor *actor)
{
    setModelEffect(&actor->lighting, 0, 0);
}

void cancelKimTo(Actor *actor)
{
    if (actor->enemyEffects[3]) {
        stopKimTo((KimTo *)actor->enemyEffects[3]);
        actor->enemyEffects[3] = 0;
    }
}

void releaseEnemyControlLock(Actor *actor)
{
    if (controlLocks & 16) {
        controlLocks &= ~16;
        limitMusicVolume(0x3fff, 0x3fff);
    }
}

void cancelGatotuAttack(Actor *actor)
{
    cancelGatotu(actor->playerIndex);
    unregisterActor(&actor->attackBody);
}

void cancelPoisonAttack(Actor *actor)
{
    if (actor->enemyEffects[3]) {
        stopPoison((PoisonCloud *)actor->enemyEffects[3]);
        actor->enemyEffects[3] = 0;
    }
}

void cancelSikiAttack(Actor *actor)
{
    if (actor->enemyEffects[3]) {
        retractSikiTrail((SikiTrail *)actor->enemyEffects[3]);
        unregisterActor(&actor->attackBody);
        actor->enemyEffects[3] = 0;
    }
}

void clearPairedCaptureTrails(Actor *actor)
{
    if (actor->attachment) {
        actor->attachment->children[0] = 0;
        if (actor->attachment->children[1])
            actor->attachment->children[1]->children[0] = 0;
    }
}

void clearCaptureTrail(Actor *actor)
{
    if (actor->attachment)
        actor->attachment->children[0] = 0;
}

// Indexed by character, including the alternate playable versions.
DATA_SECTION ActorAction enemyExitActions[114] = {
    /*   0 */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    /*  10 */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    /*  20 */ 0, 0, 0, 0, 0, clearEnemyModelEffect, clearEnemyModelEffect, clearEnemyModelEffect, 0, cancelKimTo,
    /*  30 */ 0, 0, 0, releaseEnemyControlLock, releaseEnemyControlLock, 0, cancelGatotuAttack, 0, 0, 0,
    /*  40 */ 0, 0, 0, cancelPoisonAttack, 0, 0, 0, 0, 0, 0,
    /*  50 */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    /*  60 */ 0, cancelFireBreath, 0, cancelSikiAttack, 0, 0, 0, 0, 0, 0,
    /*  70 */ 0, 0, cancelFireBreath, 0, 0, 0, 0, 0, 0, 0,
    /*  80 */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    /*  90 */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    /* 100 */ 0, 0, 0, 0, clearPairedCaptureTrails, clearCaptureTrail, clearPairedCaptureTrails, clearCaptureTrail,
};
