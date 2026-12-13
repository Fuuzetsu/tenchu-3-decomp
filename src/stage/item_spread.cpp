#include "item_actions.h"
#include "item_trail.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "view.h"

unsigned short actionItem(Actor *actor)
{
    return actor->action == 90 ? actor->actionItemCode : -1;
}

SpreadGroup *createSpreadGroup(Actor *owner, int code)
{
    SpreadGroup *group = (SpreadGroup *)allocateWorldItem(updateSpreadGroup, updateSpreadGroup, KeepItem);
    if (group) {
        group->owner = owner;
        group->phase = 0;
        group->count = 0;
        group->angle = 0.0f;
        group->category = 13011;
        group->needles = code == ItemCodeBase + 27;
    }
    return group;
}

void updateSpreadGroup(void *data)
{
    SpreadGroup *current = (SpreadGroup *)data;
    Actor *thrower = current->owner;
    int index;
    WorldItem *bladeItem;
    float angle, jitter, duration;
    if ((actionItem(thrower) != ItemCodeBase + 23 && actionItem(thrower) != ItemCodeBase + 27)
        || (stageSignals & EndStage)) {
        releaseWorldItem((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        current->shots[current->count] =
            spawnItemByCode(current->owner, current->needles ? ItemCodeBase + 27 : ItemCodeBase + 23, 0);
        current->shots[current->count]->variant = current->count;
        if (++current->count >= 8)
            ++current->phase;
        break;
    case 1:
        if (current->flags & ItemTriggered) {
            for (index = 0; index < current->count; ++index) {
                bladeItem = current->shots[index];
                releaseHeldItem(bladeItem);
                copyVector(&bladeItem->rotation, &current->owner->rotation);
                bladeItem->rotation.y = 0.0f;
                angle = 1.0471976f - (index * 0.2617994f + 0.1308997f);
                jitter = randomUnit() * 3.1415927f / 90.0f;
                if (index >= 4)
                    jitter = -jitter;
                angle += jitter;
                bladeItem->rotation.y += angle;
                duration = gameFlags & Timing50Hz ? 21.666666f : 26.0f;
                bladeItem->turnStep = -angle / duration;
                copyVector(&bladeItem->lighting.rotation, &bladeItem->rotation);
                bladeItem->traceNext = index % 2 ? 0 : 1;
            }
            releaseWorldItem((Task *)data);
        }
    }
}

#define ITEM ((WorldItem *)data)

void hitSpreadShot(void *data)
{
    switch (ITEM->phase) {
    case 0:
        flashProjectile(ITEM);
        ++ITEM->phase;
        retireWorldItem(ITEM);
    }
}

void drawSpreadShot(void *data)
{
    WorldItem *item = ITEM;
    if (worldItemVisible(ITEM)) {
        advanceModelAnimation(&ITEM->lighting);
        updateModelBounds(&ITEM->lighting);
        if (drawModel(&item->lighting, 0x1002) != -1 && (ITEM->flags & ItemInRing))
            drawMotionTrail(&itemManager->trails[item->ringIndex], &item->lighting.transform);
    }
}

void redrawSpreadShot(void *data)
{
    drawSpreadShot(ITEM);
}

void throwSpreadShot(void *data)
{
    struct {
        Vec4 next, direction;
        Actor *owner;
        Vec4 tail, left, right, head;
        WorldItem *shot;
    } s;
    int hit;
    s.shot = ITEM;
    switch (ITEM->phase) {
    case 0:
        ITEM->bodyType = 0;
        ITEM->shape = 2;
        ITEM->damageFlags = 0x30000;
        ITEM->collisionFlags |= 5;
        ITEM->damage = 30.0f;
        ITEM->height = 30.0f;
        ITEM->radius = 45.0f;
        ITEM->spawnMode = 0;
        ITEM->speed = gameFlags & Timing50Hz ? 38.4f : 32.0f;
        ITEM->speed -= randomUnit() * 2.0f;
        // Retail passes the item itself to the actor status lookup.
        ITEM->speed *= itemPower((Actor *)data);
        ITEM->rotation.y += ITEM->owner->lighting.rotation.y;
        registerWorldItem(ITEM);
        START_THROWN_TRAIL(s, ringIndex);
        ITEM->alternate = redrawSpreadShot;
        s.shot->displacement.y = 0.0f;
        s.shot->fallSpeed = -(randomUnit() * 4.0f - 2.0f);
        s.shot->verticalDrift = 0.0f;
        s.owner = ITEM->owner;
        if (s.owner->buttons & WhiteButton) {
            subtractPosition(&s.direction, &(*s.owner->cameraSlot)->target, &(*s.owner->cameraSlot)->eye);
            s.direction.w = 0.0f;
            normalizeIntoXYZ(&s.direction, &s.direction);
            s.shot->fallSpeed += s.direction.y * 18.0f;
        }
        s.shot->displacement.w = 0.0f;
        s.shot->arcAngle = 0.0f;
        copyVector(&s.shot->previousPosition, &s.shot->position);
        ++ITEM->phase;
    case 1:
        s.shot->arcAngle += s.shot->turnStep;
        if (absoluteValue(s.shot->arcAngle) >= 0.5235988f)
            ++ITEM->phase;
    case 2:
        s.shot->displacement.x = -sine(wrapAngle(s.shot->rotation.y)) * s.shot->speed;
        s.shot->displacement.z = -cosine(wrapAngle(s.shot->rotation.y)) * s.shot->speed;
        s.shot->rotation.y = wrapAngle(s.shot->rotation.y + s.shot->turnStep);
        s.shot->fallSpeed += s.shot->verticalDrift;
        s.shot->verticalDrift += 0.001f;
        s.shot->displacement.y = s.shot->fallSpeed;
    }

    // Alternate between advancing freely and tracing the last two steps.
    if (s.shot->traceNext) {
        addVector(&s.next, &s.shot->position, &s.shot->displacement);
        subtractVector(&s.shot->displacement, &s.next, &s.shot->previousPosition);
        copyVector(&s.shot->position, &s.shot->previousPosition);
        hit = traceItemStep(s.shot, &ITEM->displacement, &s.shot->lighting.position);
        copyVector(&s.shot->position, &s.shot->lighting.position);
        if (hit)
            setItemAction(ITEM, hitSpreadShot);
        s.shot->traceNext = 0;
    } else {
        copyVector(&s.shot->previousPosition, &s.shot->position);
        addPosition(&s.shot->position, &s.shot->displacement);
        copyVector(&s.shot->lighting.position, &s.shot->position);
        s.shot->traceNext = 1;
    }
    s.shot->lighting.rotation.y = wrapAngle(s.shot->rotation.y);
    s.shot->lighting.position.w = 1.0f;
    drawSpreadShot(ITEM);
    staggerItemContact(ITEM, 0, 2);
}
