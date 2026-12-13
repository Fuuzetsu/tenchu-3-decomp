#include "controller.h"
#include "item_actions.h"

CaltropGroup *createCaltropGroup(Actor *owner, ModelLighting *model, int mode)
{
    CaltropGroup *caltrops = (CaltropGroup *)allocateWorldItem(updateCaltropGroup, updateCaltropGroup, KeepItem);
    int i;
    if (caltrops) {
        assignActorSerial(caltrops);
        caltrops->owner = owner;
        caltrops->model = model;
        caltrops->phase = 0;
        caltrops->released = 0;
        caltrops->mode = mode;
        for (i = 0; i < 4; ++i)
            caltrops->parts[i] = 0;
    }
    return caltrops;
}

// Both branches allocate directly into the group. A failed allocation
// leaves a hole, and the expected count still includes the failed slot.
#define PIECE ((WorldItem *)caltrops->parts[caltrops->nextPart])
#define SPAWN_PIECE()                                                              \
    caltrops->parts[caltrops->nextPart] =                                          \
        spawnItemByCode(caltrops->owner, ItemCodeBase + 8, caltrops->mode);         \
    if (caltrops->parts[caltrops->nextPart]) {                                     \
        PIECE->part = caltrops->nextPart;                                          \
        PIECE->scatterAngle = caltrops->angle;                                     \
        PIECE->settledCount = 0;                                                   \
        PIECE->scatterMode = caltrops->mode;                                       \
        PIECE->compound = caltrops;                                                \
        assignActorSerial(PIECE);                                                  \
    }

void updateCaltropGroup(void *data)
{
    CaltropGroup *caltrops = (CaltropGroup *)data;
    int i, total;
    WorldItem *part;
    Vec4 minCorner, max, midpoint, orientation;
    float range;
    if (stageSignals & EndStage) {
        for (i = 0; i < 4; ++i) {
            part = (WorldItem *)caltrops->parts[i];
            if (part)
                part->compound = 0;
        }
        unregisterActor(caltrops);
        releaseWorldItem((Task *)data);
        return;
    }
    switch (caltrops->phase) {
    case 0:
        i = randomBelow(3);
        switch (i) {
        default:
            caltrops->angle = 0.0f;
            break;
        case 1:
            caltrops->angle = 0.34906587f;
            break;
        case 2:
            caltrops->angle = -0.34906587f;
        }
        caltrops->registered = 0;
        caltrops->nextPart = 0;
    case 2:
    case 4:
    case 6:
        if (onlineSessionActive()) {
            if (caltrops->nextPart) {
                SPAWN_PIECE()
            }
        } else {
            SPAWN_PIECE()
        }
        ++caltrops->nextPart;
        ++caltrops->phase;
        break;
    case 1:
    case 3:
    case 5:
        ++caltrops->phase;
        break;
    case 7:
        if (!caltrops->released)
            break;
        ++caltrops->phase;
    case 8:
        for (i = 0; i < 4; ++i) {
            if (caltrops->parts[i])
                releaseHeldItem(caltrops->parts[i]);
        }
        ++caltrops->phase;
        caltrops->expected = caltrops->nextPart;
        if (onlineSessionActive())
            --caltrops->expected;
        caltrops->nextPart = 0;
        break;
    case 9:
        total = 0;
        for (i = 0; i < 4; ++i) {
            part = (WorldItem *)caltrops->parts[i];
            if (part && part->settledCount)
                ++total;
        }
        if (total != caltrops->expected)
            break;
        ++caltrops->phase;
    case 10:
        // Enclose the remaining parts with one cylinder. Its center
        // lies at the maximum Y, with negative height toward the top.
        total = 0;
        minCorner.x = 1000000.0f;
        minCorner.y = 1000000.0f;
        minCorner.z = 1000000.0f;
        minCorner.w = 1.0f;
        max.x = -1000000.0f;
        max.y = -1000000.0f;
        max.z = -1000000.0f;
        max.w = 1.0f;
        for (i = 0; i < 4; ++i) {
            part = (WorldItem *)caltrops->parts[i];
            if (part) {
                ++total;
                if (minCorner.x > part->position.x)
                    minCorner.x = FLOAT_COMPONENT(part->position.x);
                if (minCorner.y > part->position.y)
                    minCorner.y = FLOAT_COMPONENT(part->position.y);
                if (minCorner.z > part->position.z)
                    minCorner.z = FLOAT_COMPONENT(part->position.z);
                if (part->position.x > max.x)
                    max.x = FLOAT_COMPONENT(part->position.x);
                if (part->position.y > max.y)
                    max.y = FLOAT_COMPONENT(part->position.y);
                if (part->position.z > max.z)
                    max.z = FLOAT_COMPONENT(part->position.z);
            }
        }
        if (total) {
            caltrops->expected = total;
            copyVector(&midpoint, &minCorner);
            midpoint.x += (max.x - minCorner.x) * 0.5f;
            midpoint.y = FLOAT_COMPONENT(max.y);
            midpoint.z += (max.z - minCorner.z) * 0.5f;
            midpoint.w = 1.0f;
            setOrigin(&orientation);
            range = distanceXZ(&minCorner, &max) * 0.5f;
            initBody(caltrops, &midpoint, &orientation, range, minCorner.y - max.y - 10.0f, ItemCodeBase + 8);
        }
        caltrops->bodyType = 0;
        caltrops->shape = 2;
        caltrops->collisionFlags |= 4;
        caltrops->damageFlags = 0x50000;
        caltrops->damage = 3.0f;
        if (!caltrops->registered) {
            registerActor(caltrops);
            ++caltrops->registered;
        }
        caltrops->phase = 11;
        break;
    case 11:
        staggerItemContact(caltrops, 0, 2);
        total = 0;
        for (i = 0; i < 4; ++i) {
            part = (WorldItem *)caltrops->parts[i];
            if (part)
                ++total;
        }
        if (!total) {
            unregisterActor(caltrops);
            releaseWorldItem((Task *)data);
            return;
        }
        if (caltrops->expected != total)
            caltrops->phase = 10;
    }
}
