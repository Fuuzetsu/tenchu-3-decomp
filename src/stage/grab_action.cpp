#include "grab_action.h"
#include "screen.h"

int grabTargetReleased(Actor *actor, Actor *target)
{
    ActorImpact *hit = &actor->impact;
    return target->action != 77;
}

int grabHolderReleased(Actor *actor, Actor *holder)
{
    ActorImpact *hit = &actor->impact;
    if (holder->action != 76) {
        hit->launchAnimation = 27;
        hit->fallAnimation = 28;
        hit->downAnimation = 41;
        hit->getUpAnimation = 42;
        hit->knockedDown = 0;
        hit->drift = 0;
        hit->delay = 0;
        return 1;
    }
    return 0;
}

void setKnockdownTime(Actor *actor, int frames)
{
    if (gameFlags & Timing50Hz)
        frames = frames * 50 / 60;
    actor->knockdownTime = frames;
}
