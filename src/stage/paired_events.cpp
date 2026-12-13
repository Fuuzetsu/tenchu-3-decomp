#include "actor_events.h"
#include "damage_contact.h"
#include "linkage.h"
#include "scene_actor.h"

void damageScenePlayer(Actor *source, unsigned *value)
{
    int *param = (int *)value;
    Actor *target;
    float amount;
    source->damage = (float)*param;
    source->damageFlags = 0;
    target = playerActors[0];
    amount = protectedDamage(target, source);
    target->impact.reaction = 0;
    damageActor(target, amount, source);
}

DATA_SECTION ActorFrameEvent em15PairedEvents[] = {
    {1, FrameSound, 4, 0},
    {1, FrameSound, 1003, 0},
    {19, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 10},
    {96, FrameSound, 64, 0},
    {132, FrameSound, 3007, 0},
    {158, FrameSound, 3376, 0},
    {183, FrameSound, 3468, 0},
    {183, FrameSound, 1001, 0},
    {298, FrameSound, 3469, 0},
    {301, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {302, FrameSound, 3, 0},
    {302, FrameSound, 1002, 0},
    {312, FrameSound, 3469, 0},
    {317, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {319, FrameSound, 4, 0},
    {319, FrameSound, 1002, 0},
    {346, FrameSound, 3469, 0},
    {350, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {352, FrameSound, 4, 0},
    {352, FrameSound, 1002, 0},
    {363, FrameSound, 3469, 0},
    {367, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {368, FrameSound, 4, 0},
    {368, FrameSound, 1001, 0},
    {378, FrameSound, 3469, 0},
    {381, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {383, FrameSound, 4, 0},
    {383, FrameSound, 1002, 0},
    {398, FrameSound, 3469, 0},
    {402, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {403, FrameSound, 4, 0},
    {403, FrameSound, 1002, 0},
    {413, FrameSound, 3469, 0},
    {416, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {418, FrameSound, 4, 0},
    {418, FrameSound, 1002, 0},
    {426, FrameSound, 3469, 0},
    {430, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {432, FrameSound, 4, 0},
    {432, FrameSound, 1001, 0},
    {437, FrameSound, 3469, 0},
    {442, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {444, FrameSound, 4, 0},
    {444, FrameSound, 1002, 0},
    {445, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 5},
    {462, FrameSound, 3469, 0},
    {467, FrameSound, 4, 0},
    {467, FrameSound, 1001, 0},
    {549, FrameSound, 3378, 0},
    {549, FrameSound, 26, 0},
    {549, FrameSound, 1003, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent bs05PairedEvents[] = {
    {3, FrameSound, 4, 0},
    {3, FrameSound, 1003, 0},
    {106, FrameSound, 4, 0},
    {106, FrameSound, 1003, 0},
    {106, FrameParamCallback, (unsigned)(unsigned long)damageScenePlayer, 20},
    {-1, FrameEnd, ~0u, ~0u}
};
