#include "grab_action.h"
#include "model_motion.h"
#include "projection.h"
#include "view.h"

void alignSharedMotion(Actor *actor, int animation)
{
    struct {
        Vec4 point;
        Matrix4 rotation;
        float unused;
        ActorAnimation *motion;
    } s;
    s.motion = &actor->sharedAnimations[animation];
    actorMotionPosition(&s.point, s.motion->bank, &actor->lighting, s.motion->offset, 0);
    applyRotationY(&s.rotation, &identity, actor->lighting.rotation.y);
    setProjection(&s.rotation);
    transformAndOffset(&s.point, &actor->lighting.position);
    actor->lighting.position.x = actor->stagePosition.x - s.point.x + actor->lighting.position.x;
    actor->lighting.position.z = actor->stagePosition.z - s.point.z + actor->lighting.position.z;
}

void stepThrownActor(Actor *actor)
{
    actor->dropSpeed += 0.2f;
    actor->lighting.position.y += actor->dropSpeed;
    addActorMovement(actor, actor->lighting.rotation.y, actor->speedDecay);
    actor->speedDecay -= 0.05f;
    if (actor->speedDecay < 0)
        actor->speedDecay = 0;
}

void startThrownContact(Actor *actor, float damage, unsigned flags, short impact)
{
    beginAttack(actor, damage, flags, 0x60000, impact);
}

void endThrownContact(Actor *actor)
{
    endAttack(actor);
    actor->shape = 0;
}
