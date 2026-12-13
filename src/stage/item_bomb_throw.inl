    struct {
        int hit;
        Vec4 next;
        Actor *actor, *owner;
        float heading, sideAngle;
        WorldItem *body;
    } s;
#ifndef GRENADE
    float savedRadius;
#endif
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
#ifdef GRENADE
        s.owner = s.body->owner;
        startGrenadeTimer(ITEM);
#else
#ifndef FLASH_BOMB
        ITEM->postAction = updateSmokeBomb;
#endif
        s.body->actionTime = 0;
        s.owner = ITEM->owner;
#endif
        switch (s.body->spawnMode) {
        default:
#ifdef GRENADE
            s.body->speed = 18.0f;
            s.heading = turnHeading(s.owner->lighting.rotation.y, 0.05235988f);
#else
            s.body->speed = 12.0f;
            s.body->displacement.y = 24.0f;
            s.heading = s.owner->lighting.rotation.y;
#endif
            break;
        case 1:
#ifdef GRENADE
            s.body->speed = 7.0f;
#else
            s.body->speed = 10.0f;
            s.body->displacement.y = -2.0f;
#endif
            s.heading = turnHeading(s.owner->lighting.rotation.y, 2.792527f);
            s.sideAngle = wrapAngle(s.owner->lighting.rotation.y + 1.5707964f);
            s.body->position.x -= sine(s.sideAngle) * 20.0f;
            s.body->position.z -= cosine(s.sideAngle) * 20.0f;
            ITEM->flags |= ItemInFlight;
            break;
        case 2:
#ifdef GRENADE
            s.body->speed = 7.0f;
#else
            s.body->speed = 10.0f;
            s.body->displacement.y = -2.0f;
#endif
            s.heading = turnHeading(s.owner->lighting.rotation.y, -2.792527f);
            s.sideAngle = wrapAngle(s.owner->lighting.rotation.y + 1.5707964f);
            s.body->position.x += sine(s.sideAngle) * 20.0f;
            s.body->position.z += cosine(s.sideAngle) * 20.0f;
            ITEM->flags |= ItemInFlight;
            break;
        case 8:
        case 9:
            s.body->speed = 0.0f;
            s.heading = s.owner->lighting.rotation.y;
#ifndef GRENADE
            s.body->displacement.y = 1.0f;
#endif
            break;
        case 10:
            s.body->speed = randomUnit() * 2.0f + 10.0f;
            s.heading = turnHeading(s.body->owner->rotation.y, 3.1415927f);
            copyVector(&s.body->position, &s.body->owner->position);
            ITEM->flags |= 0x4000 | ItemInFlight;
#ifndef GRENADE
            s.body->displacement.y = 1.0f;
#endif
        }
        if (gameFlags & Timing50Hz)
            s.body->speed *= 1.2f;
#ifndef GRENADE
        s.body->bounceSpeed = -1.0f;
#endif
        aimThrownItem(ITEM, &s.body->velocity, s.heading);
        scaleXYZ(&s.body->surfaceNormal, &s.body->velocity, -1.0f);
#ifdef GRENADE
        s.body->timer = 0;
        switch (s.body->spawnMode) {
        case 0:
            s.body->displacement.y = grenadeRebound(s.body->velocity.y);
            // Fall through. The initial bounce is overwritten even for an aimed throw.
        case 8:
        case 9:
            s.body->displacement.y = 1.0f;
            break;
        default:
            s.body->displacement.y = -2.0f;
        }
        s.body->displacement.w = 0.0f;
        if (!(ITEM->flags & ItemHasFuse)) {
            createFuse(&s.body->lighting, &s.body->lighting.position);
            ITEM->flags |= ItemHasFuse;
        }
        ++ITEM->phase;
    case 1:
#else
        s.body->displacement.w = 0.0f;
        s.body->timer = 0;
#endif
        ++ITEM->phase;
    }
#ifdef GRENADE
    START_ITEM_STEP_FROM(ITEM, s.body, s.actor, s.next, s.body)
#else
    START_ITEM_STEP(ITEM, s.body, s.actor, s.next)
#endif
#define SAVED_RADIUS savedRadius
#include "item_bomb_step.inl"
#undef SAVED_RADIUS
