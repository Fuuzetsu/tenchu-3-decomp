#include "scene_actor.h"
#include "camera_control.h"

// The lead plays its own animation. The partner uses the lead's bank.
template <int Animation, void (*play)(Actor *, int, int)>
void jointAttacker(Actor *actor)
{
    Actor *victim;
    switch (actor->phase) {
    case 0:
        actor->alternate = drawSceneActor;
        setActorAnchors(actor, 0);
        play(actor, Animation, 0);
        actor->lighting.motionFlags |= 1;
        victim = actor->shotSubject;
        startCameraShot(actor->playerIndex, actor->shotId, 0,
                        &actor->lighting.position, &victim->lighting.position,
                        &actor->lighting.rotation.y, &victim->lighting.rotation.y,
                        &victim->lighting.position);
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            actor->requests = 1;
            ++actor->phase;
        }
        break;
    }
}

template <int Animation>
void jointVictim(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->alternate = drawSceneActor;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, Animation, 0);
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            actor->requests = 1;
            ++actor->phase;
        }
        break;
    }
    playFrameEvents(actor, actor->events);
}

// Each triplet occupies consecutive slots in all three player action tables.
template void jointAttacker<9, playActorAnimation>(Actor *);
template void jointAttacker<10, playSharedAnimation>(Actor *);
template void jointVictim<11>(Actor *);
template void jointAttacker<12, playActorAnimation>(Actor *);
template void jointAttacker<13, playSharedAnimation>(Actor *);
template void jointVictim<14>(Actor *);
template void jointAttacker<20, playActorAnimation>(Actor *);
template void jointAttacker<21, playSharedAnimation>(Actor *);
template void jointVictim<22>(Actor *);
template void jointAttacker<110, playActorAnimation>(Actor *);
template void jointAttacker<111, playSharedAnimation>(Actor *);
template void jointVictim<112>(Actor *);
