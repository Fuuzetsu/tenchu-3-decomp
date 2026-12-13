#include "actor_events.h"
#include "item_actions.h"
#include "item_flight.h"

#define ITEM ((WorldItem *)data)
#define GROUND landCaltrop
#define OBSTACLE bounceCaltrop

void landCaltrop(void *data)
{
    struct {
        int hit;
        WorldItem *body;
    } s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        if (!s.body->timer++)
            s.body->bounceSpeed = -3.0f;
        if (s.body->timer < 3) {
            ITEM->speed = 4.0f;
            ITEM->displacement.y = s.body->bounceSpeed;
            s.body->bounceSpeed *= 0.4f;
            ITEM->displacement.w = 0.0f;
            ++ITEM->phase;
        } else {
            copyVector(&ITEM->position, &ITEM->lighting.position);
            ITEM->bodyType = 0;
            ITEM->shape = 2;
            ITEM->collisionFlags |= 5;
            ITEM->damageFlags = 0x50000;
            ITEM->damage = 3.0f;
            ++s.body->settledCount;
            ITEM->phase = 2;
            drawItemModel(ITEM);
            return;
        }
        break;
    case 2:
    case 3:
        if (checkItemSupport(ITEM) == 2) {
            setItemAction(ITEM, scatterCaltrop);
            ITEM->spawnMode = 9;
            ITEM->flags &= ~ActiveItem;
        }
        drawItemModel(ITEM);
        return;
    }
    STEP_ITEM_XZ(ITEM, s.body);
#define FLAG_OWNER ITEM
#include "item_arc_step.inl"
#undef FLAG_OWNER
}

#define FLAG_OWNER s.body

void bounceCaltrop(void *data)
{
    struct {
        int hit;
        WorldItem *body;
    } s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        ITEM->flags &= ~IgnoreItemOwner;
        turnItemFromSurface(ITEM, &s.body->velocity);
        ++ITEM->phase;
    }
    STEP_ITEM_XZ(ITEM, s.body);
#include "item_arc_step.inl"
    projectItemShadow(ITEM);
}

void scatterCaltrop(void *data)
{
    struct {
        int hit;
        Vec4 next;
        Actor *actor, *owner;
        float heading, sideAngle;
        WorldItem *body;
    } s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        s.owner = ITEM->owner;
        switch (s.body->scatterMode) {
        default:
            s.heading = turnHeading(s.owner->lighting.rotation.y, 3.1415927f + s.body->scatterAngle);
            s.body->displacement.y = 0.0f;
            break;
        case 1:
            s.heading = turnHeading(s.owner->lighting.rotation.y, 2.0943952f + s.body->scatterAngle);
            s.body->displacement.y = 0.0f;
            s.sideAngle = wrapAngle(s.owner->lighting.rotation.y + 1.5707964f);
            s.body->position.x -= sine(s.sideAngle) * 20.0f;
            s.body->position.z -= cosine(s.sideAngle) * 20.0f;
            ITEM->flags |= ItemInFlight;
            break;
        case 2:
            s.heading = turnHeading(s.owner->lighting.rotation.y, -2.0943952f + s.body->scatterAngle);
            s.body->displacement.y = 0.0f;
            s.sideAngle = wrapAngle(s.owner->lighting.rotation.y + 1.5707964f);
            s.body->position.x += sine(s.sideAngle) * 20.0f;
            s.body->position.z += cosine(s.sideAngle) * 20.0f;
            ITEM->flags |= ItemInFlight;
            break;
        case 5:
            s.heading = turnHeading(s.owner->lighting.rotation.y, 3.1415927f + s.body->scatterAngle);
            s.body->displacement.y = -10.0f - randomUnit();
            break;
        case 8:
        case 9:
            s.heading = s.owner->lighting.rotation.y;
            s.body->displacement.y = 0.0f;
        }
        if (s.body->scatterMode == 9) {
            s.body->speed = 0.0f;
            s.heading = 0.0f;
        } else {
            switch (s.body->part) {
            case 0:
                s.body->speed = 1.5f;
                break;
            case 1:
                s.body->speed = 5.0f;
                s.heading = turnHeading(s.heading, 0.7853982f);
                break;
            case 2:
                s.body->speed = 5.0f;
                break;
            default:
                s.body->speed = 5.0f;
                s.heading = turnHeading(s.heading, -0.7853982f);
            }
        }
        s.body->bounceSpeed = -1.0f;
        itemHeading(&s.body->velocity, s.heading);
        STEP_ITEM_XZ(ITEM, s.body);
        s.body->displacement.w = 0.0f;
        ++ITEM->phase;
        s.body->actionTime = 0;
        s.body->timer = 0;
        break;
    case 1:
        if (!s.body->part) {
            if (s.body->actionTime++ > 10) {
                playActorSound(36, ITEM);
                ++ITEM->phase;
            }
        } else {
            ++ITEM->phase;
        }
    }
    START_ITEM_STEP(ITEM, s.body, s.actor, s.next)
#include "item_arc_step.inl"
}
