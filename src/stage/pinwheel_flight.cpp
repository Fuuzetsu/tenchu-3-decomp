#include "item_actions.h"
#include "item_flight.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"

CollisionBody *attachPinwheel(WorldItem *item)
{
    struct {
        Matrix4 inverse;
        int padding;
        Actor *target;
        float distance, scale;
        Vec4 position;
        int joint;
        WorldItem *wheel;
        float nearest;
        int selected;
    } s;
    s.wheel = item;
    s.nearest = 1000000.0f;
    s.scale = 0.7f;
    s.selected = -1;
    CollisionBody *source = s.wheel->source;
    if (source && !s.wheel->contactType) {
        if (source == item->owner)
            return 0;
        if ((source->category >= 1 && source->category <= 4) ||
            (source->category >= 100 && source->category < ItemCodeBase)) {
            Vec4 pivot;
            s.target = (Actor *)source;
            for (s.joint = 8; s.joint < s.target->lighting.jointCount; ++s.joint) {
                jointPosition(&s.position, &s.target->lighting, s.joint);
                s.distance = distanceSquared(&s.position, &s.wheel->position);
                if (s.nearest > s.distance) {
                    copyVector(&pivot, &s.position);
                    s.nearest = FLOAT_COMPONENT(s.distance);
                    s.selected = s.joint;
                }
            }
            if (s.selected > -1) {
                subtractPositionInPlace(&s.wheel->lighting.position, &pivot);
                if (s.nearest > 400.0f)
                    s.scale = 0.35f;
                scaleXYZInPlace(&s.wheel->lighting.position, s.scale);
                s.wheel->lighting.position.w = 1.0f;
                attachModel(&s.wheel->lighting, &s.target->lighting, s.selected, 0);
                s.wheel->hitBody = source;

                // Remove translation before expressing the tilted blade in joint space.
                setOrigin(&pivot);
                attachmentMatrix(&s.inverse, &s.target->lighting, s.selected, 0);
                setTranslation(&s.inverse, &pivot);
                setTranslation(&s.wheel->lighting.transform, &s.wheel->lighting.position);
                inverseMatrix(&s.inverse, &s.inverse);
                applyRotationX(&s.wheel->lighting.transform, &s.wheel->lighting.transform, -1.0471976f);
                multiplyMatrices(&s.wheel->lighting.joints->current, &s.inverse, &s.wheel->lighting.transform);
                setItemAction(item, CONTACT_ACTION(item, ItemGround));
                item->flags |= NoItemShadow | ItemAttached;
                item->bodyType = 0;
                item->shape = 0;
                unregisterWorldItem(item);
            }
        }
    }
    return s.wheel->hitBody;
}

#define SETTLE_PINWHEEL(item)                         \
    setItemAction(item, landPinwheel);                 \
    item->lighting.position.y -= 10.0f;                \
    item->position.y -= 10.0f;                         \
    item->radius = 10.0f;                              \
    item->height = -10.0f;                             \
    activateWorldItem(item);                           \
    registerWorldItem(item)

void movePinwheel(WorldItem *item)
{
    int hit = moveWorldItem(item, &item->displacement, &item->lighting.position,
                            &item->surfaceNormal, 0.0f, &item->lowFlags);
    copyVector(&item->position, &item->lighting.position);
    if (hit & ItemHitFloor) {
        SETTLE_PINWHEEL(item);
    } else if (hit) {
        if (!(item->flags & ItemOnSpecialWall)) {
            SETTLE_PINWHEEL(item);
        } else {
            setItemAction(item, bouncePinwheel);
            item->radius = 10.0f;
            item->height = -10.0f;
        }
    } else {
        WorldItem *wheel = item;
        item->displacement.y += wheel->gravity;
        item->speed -= 0.06f;
        if (0.0f >= item->speed)
            item->speed = 0.0f;
    }
}

#define ITEM ((WorldItem *)data)

void bouncePinwheel(void *data)
{
    WorldItem *wheel = ITEM;
    Vec4 direction;
    switch (ITEM->phase) {
    case 0:
        wheel->gravity = 0.0f;
        zeroVector(&wheel->displacement);
        ++ITEM->phase;
        break;
    case 1:
        wheel->gravity += 0.008f;
    }
    movePinwheel(ITEM);
    // The original passes a local direction without first writing to it.
    directionAngles(&wheel->lighting.rotation, &direction);
    drawItemModel(ITEM);
    projectItemShadow(ITEM);
}

void landPinwheel(void *data)
{
    WorldItem *wheel = ITEM;
    Matrix4 joint;
    if (!wheel->lighting.parent) {
        switch (ITEM->phase) {
        case 0:
            if (wheel->lighting.rotation.x > -0.3f)
                wheel->lighting.rotation.x = 1.0471976f;
            ++ITEM->phase;
        }
        if (checkItemSupport(ITEM) == 2) {
            setItemAction(ITEM, bouncePinwheel);
            wheel->spawnMode = 9;
            ITEM->flags &= ~ActiveItem;
        }
        drawItemModel(ITEM);
    } else {
        if (wheel->lighting.parent->renderFlags & 0x400) {
            retireWorldItem(ITEM);
            return;
        }
        if (worldItemVisible(ITEM)) {
            attachmentMatrix(&joint, wheel->lighting.parent, wheel->lighting.parentJoint,
                             wheel->lighting.attachmentMode);
            multiplyMatrices(&wheel->lighting.transform, &joint, &wheel->lighting.joints->current);
            updateModelBounds(&wheel->lighting);
            setJointMatrices(&wheel->lighting);
            drawModel(&wheel->lighting, 0x1002);
        }
        jointPosition(&ITEM->position, wheel->lighting.parent, wheel->lighting.parentJoint);
    }
    staggerItemContact(ITEM, 2, 0);
}

void launchPinwheel(void *data)
{
    WorldItem *current = ITEM;
    float direction;
    Actor *actor;
    Vec4 end;
    switch (ITEM->phase) {
    case 0:
        ITEM->flags |= IgnoreItemOwner;
        ITEM->radius = 10;
        ITEM->height = 20;
        ITEM->bodyType = 2;
        ITEM->shape = 0;
        current->hitBody = 0;
        zeroVector(&ITEM->surfaceNormal);
        ITEM->postAction = checkPinwheelTrigger;
        registerWorldItem(ITEM);
        ITEM->lighting.position.x = ITEM->position.x;
        ITEM->lighting.position.y = ITEM->position.y;
        ITEM->lighting.position.z = ITEM->position.z;
        ITEM->lighting.position.w = ITEM->position.w;
        current->speed = gameFlags & Timing50Hz ? 28.8f : 24.0f;
        current->speed *= itemPower(ITEM->owner);
        direction = turnHeading(current->owner->rotation.y, 0.052359879f);
        copyVector(&current->lighting.rotation, &current->owner->rotation);
        aimPinwheel(ITEM, &current->velocity, direction);
        current->timer = 0;
        scaleXYZ(&current->displacement, &current->velocity, current->speed);
        current->displacement.y += 0.0f;
        current->displacement.w = 0.0f;
        current->gravity = 0.0f;
        ++ITEM->phase;
        break;
    case 1:
        if (attachPinwheel(ITEM))
            return;
        current->gravity += 0.008f;
    }
    START_ITEM_STEP_FROM(ITEM, current, actor, end, current)
    movePinwheel(ITEM);
    directionAngles(&current->lighting.rotation, &ITEM->displacement);
    drawItemModel(ITEM);
    projectItemShadow(ITEM);
}
