#include "actor_events.h"
#include "enemy.h"
#include "equipment.h"
#include "hit_action.h"
#include "screen.h"

void slowHitPair(Actor *target, CollisionBody *source)
{
    if (target)
        target->lighting.slowFrames = 4;
    if (source) {
        if ((source->category >= 1 && source->category < 10) ||
            (source->category >= 1000 && source->category < 10000))
            ((Actor *)source)->lighting.slowFrames = 4;
    }
}

void vibrateAttacker(CollisionBody *source)
{
    int last = gameFlags & SplitScreen ? 1 : 0;
    for (int i = 0; i <= last; ++i) {
        if (playerActors[i] == source)
            vibrate(i, 0, 100, 18);
    }
}

void countFlameHit(Actor *actor, CollisionBody *source)
{
    if (source) {
        if (source->category == 12000)
            ++actor->flameHits;
    } else {
        actor->flameHits = 0;
    }
}

void startHitShot(Actor *actor, CollisionBody *source)
{
    Actor *attacker;
    if (!source)
        return;
    if (!(source->damageFlags & 0x1000000))
        return;
    if ((source->category >= 1 && source->category < 10) ||
        (source->category >= 1000 && source->category < 10000)) {
        attacker = (Actor *)source;
        if (attacker->cameraMode != 49) {
            attacker->cameraMode = 49;
            attacker->shotTarget = (Actor *)source;
            attacker->shotSubject = actor;
            switch (attacker->type->character) {
            case 0: case 1: case 2:
                attacker->shotId = 6;
                break;
            default:
                attacker->shotId = 25;
            }
        }
    }
}

void playHitAnimation(Actor *actor, CollisionBody *source, int animation, int voice, int joint, int blend)
{
    if (!(actor->category >= 3000 && actor->category < 5100) && (source->damageFlags & 0x100))
        applyTimedEffect(actor, 20, 0, 2, actor->lastAttacker);
    playActorAnimation(actor, animation, blend);
    actor->lighting.frame = 0;
    if (!isPlayerActor(actor)) {
        displayActorHealth(actor, actor->lastAttacker, 1, actorEffect(actor) ? 1 : 0);
    } else {
        if (onlineSessionActive() && actor->lastAttacker && isPlayerActor(actor->lastAttacker))
            displayActorHealth(actor, actor->lastAttacker, 1, actorEffect(actor) ? 1 : 0);
        recordNoise(&actor->stagePosition, 6250000);
    }
    if (voice > -1)
        playActorVoice(actor, voice);
    playHitEffects(actor, source, joint);
    playModelChannel(&actor->lighting, 0, 3, 1);
    playModelChannel(&actor->lighting, 1, 5, 1);
    if (!(source->damageFlags & 0x800000))
        updateAttackerEffect(actor, source);
    startHitShot(actor, source);
}
