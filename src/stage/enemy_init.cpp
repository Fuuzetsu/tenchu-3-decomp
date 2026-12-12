#include "enemy.h"
#include "results.h"

int addCollectedFunds(Actor *actor, int amount)
{
    actor->collectedFunds += amount;
    if (actor->collectedFunds > 1000)
        actor->collectedFunds = 1000;
    if (isPlayerActor(actor))
        missionStats[actor->playerIndex].collectedFunds = actor->collectedFunds;
    return actor->collectedFunds;
}

void clearCollectedFunds(Actor *actor)
{
    actor->collectedFunds = 0;
    if (isPlayerActor(actor))
        missionStats[actor->playerIndex].collectedFunds = 0;
}

void initActorInput(ActorInputHistory *history, unsigned char **patterns)
{
    int i;
    history->index = 0;
    for (i = 0; i < 64; ++i)
        history->bytes[i] = 0;
    history->patterns = patterns;
}

void subtractInPlace(Vec4 *out, const Vec4 *other)
{
    out->x -= other->x;
    out->y -= other->y;
    out->z -= other->z;
    out->w -= other->w;
}

// Sample joint one in animation zero with an identity model transform.
void measureLocalAnchor(Actor *actor)
{
    Vec4 oldPosition, angles;
    ActorAnimation *anim;
    copyVector(&oldPosition, &actor->lighting.position);
    copyVector(&angles, &actor->lighting.rotation);
    zeroVector(&actor->lighting.position);
    zeroVector(&actor->lighting.rotation);
    anim = actor->animations;
    initModelAnimation(&actor->lighting, anim->bank, anim->offset);
    jointPosition(&actor->localAnchor, &actor->lighting, 1);
    subtractInPlace(&actor->localAnchor, &actor->lighting.position);
    copyVector(&actor->lighting.position, &oldPosition);
    copyVector(&actor->lighting.rotation, &angles);
}
