#include "camera_control.h"
#include "scene_actor.h"

void pairedLeadAction(Actor *actor)
{
    Actor *victim = 0;
    switch (actor->phase) {
    case 0:
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 164, 0);
        actor->lighting.motionFlags |= 1;
        victim = actor->shotSubject;
        startCameraShot(actor->playerIndex, actor->shotId, 0,
                        &actor->lighting.position, &victim->lighting.position,
                        &actor->lighting.rotation.y, &victim->lighting.rotation.y,
                        &victim->lighting.position);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->requests = 1;
        ++actor->phase;
    }
}

void pairedHelperAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 165, 0);
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->requests = 1;
        ++actor->phase;
    }
}

void pairedVictimAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 166, 0);
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->requests = 1;
        ++actor->phase;
    }
    playFrameEvents(actor, actor->events);
}
