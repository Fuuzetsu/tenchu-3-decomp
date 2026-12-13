#include "weapon_effects.h"
#include "actor_events.h"
#include "attachment.h"
#include "enemy.h"
#include "model_draw.h"
#include "model_motion.h"
#include "projection.h"
#include "terrain.h"

void drawFlyingModel(WeaponEffect *effect)
{
    WeaponPreset *profile = &weaponPresets[effect->preset];
    if (enemyShutdown) {
        effect->update = cancelWeaponEffect;
        return;
    }
    if (effect->parent) {
        if (effect->parent->renderFlags & 0x400) {
            effect->update = cancelWeaponEffect;
            return;
        }
        if (effect->parent->renderFlags & 0x200)
            return;
    }
    updateModelBounds(&effect->model);
    setJointMatrices(&effect->model);
    drawModel(&effect->model, 0x1002);
}

int findContactJoint(WeaponEffect *effect)
{
    struct {
        float distance;
        Vec4 position;
        Actor *actor;
        int closest;
        ModelLighting *model;
        int joint;
        CollisionBody *body;
    } s;
    s.body = effect->contact;
    if (!s.body)
        return 0;
    if (s.body->category >= ItemCodeBase)
        return 0;
    effect->jointDistanceSquared = 1000000.0f;
    s.actor = (Actor *)s.body;
    s.model = &s.actor->lighting;
    s.closest = 0;
    for (s.joint = 8; s.joint < s.model->jointCount; ++s.joint) {
        jointPosition(&s.position, s.model, s.joint);
        s.distance = distanceSquared(&s.position, &effect->position);
        if (s.distance < effect->jointDistanceSquared) {
            copyVector(&effect->target, &s.position);
            effect->jointDistanceSquared = FLOAT_COMPONENT(s.distance);
            s.closest = s.joint;
        }
    }
    if (s.closest) {
        effect->parent = s.model;
        effect->joint = s.closest;
    }
    return s.closest;
}

int traceFlyingModel(WeaponEffect *effect, int sound)
{
    struct {
        int found, side;
        WeaponPreset *profile;
        int hit;
        Vec4 a, b, c;
        CollisionBody *body;
        ModelLighting *model;
        CollisionResult result;
        Vec4 step, start;
    } s;
    s.model = &effect->model;
    s.body = effect;
    scaleXYZ(&s.step, &effect->velocity, 2.5f);
    subtractPosition(&s.start, &s.model->position, &s.step);
    s.profile = &weaponPresets[effect->preset];
    setProjection(&s.model->transform);
    transformEffectPoint(&s.body->position, &s.profile->end, &s.start);
    s.hit = traceStageLine(s.body, &s.step, &s.result, 0x60000, 0);
    if (!s.hit) {
        s.found = terrainTriangleSide(&s.body->position, &s.a, &s.b, &s.c, &s.side);
        if (!s.found) {
            // No terrain face under the starting point.
        } else if (s.side != 1)
            s.hit = 1;
        if (effect->position.y > 100) {
            s.hit = 1;
            return s.hit;
        }
        if (s.hit && sound)
            playActorSound(18, effect);
    } else {
        if (sound)
            playActorSound(19, effect);
    }
    setProjection(&s.model->transform);
    transformEffectPoint(&s.body->position, &s.profile->end, &s.model->position);
    s.body->position.w = 1;
    return s.hit;
}
