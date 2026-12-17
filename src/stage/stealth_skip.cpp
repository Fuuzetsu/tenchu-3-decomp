#include "actor_terrain.h"
#include "screen.h"
#include "stealth.h"

void finishSkippedStealth(Actor *actor)
{
    int grounded;
    float height;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->combatFlags &= ~64;
        actor->lighting.motionFlags &= ~1;
        actor->lighting.rotation.y = actor->viewHeading;
        actor->flags &= ~0x100;
        copyVector(&actor->lighting.position, &actor->stagePosition);
        height = FLOAT_COMPONENT(actor->lighting.position.y);
        if (actor->stateFlags & 0x200)
            grounded = findStealthFloor(actor, &height);
        else {
            grounded = 1;
            height = FLOAT_COMPONENT(actor->lighting.position.y);
        }
        if (grounded) {
            actor->lighting.position.y = height;
            if (actor->buttons & LeftTrigger)
                playActorAnimation(actor, 135, 0);
            else
                playActorAnimation(actor, 0, 0);
        } else
            playActorAnimation(actor, 63, 0);
        if (actor->partner) {
            Actor *victim = actor->stealth.other;
            if (!(victim->stateFlags & 0x200)) {
                copyVector(&victim->lighting.position, &victim->stagePosition);
                playActorAnimation(victim, 216, 0);
                if (victim->action != 24) {
                    setActorAction(victim, 24);
                    victim->stateFlags = 0x80;
                }
            }
        }
        unpairActors(actor);
        blendModelChannel(&actor->lighting, 2, 0, 1.0f);
        actor->stealthFlash = 2;
        ++actor->phase;
    case 1:
        drawScreenQuad(0xffffff, 0x40808080, 1, 1);
        if (--actor->stealthFlash < 0)
            ++actor->phase;
        break;
    case 2:
        actor->stateFlags &= ~64;
        ++actor->phase;
        break;
    case 3:
        switch (actor->animation) {
        default: setActorAction(actor, 0); break;
        case 135: setActorAction(actor, 16); break;
        case 63: setActorAction(actor, 28);
        }
    }
}

void skipStealthAttack(Actor *actor)
{
    actor->updateAction = finishSkippedStealth;
    actor->phase = 0;
}
