#include "actor_contact.h"
#include "model_motion.h"
#include "projection.h"
#include "view.h"

void oppositeMotionOffset(Actor *actor, int animation, float *x, float *z)
{
    struct {
        Vec4 offset;
        Matrix4 basis;
        float heading;
        ActorAnimation *motion;
    } s;
    s.motion = &actor->animations[animation];
    actorMotionPosition(&s.offset, s.motion->bank, &actor->lighting, s.motion->offset, 0);
    addDisplacement(&s.offset, &s.offset, &s.offset);
    s.heading = turnHeading(actor->lighting.rotation.y, 3.1415927f);
    applyRotationY(&s.basis, &identity, s.heading);
    setProjection(&s.basis);
    transformVectorInPlace(&s.offset);
    *x = s.offset.x;
    *z = s.offset.z;
}
