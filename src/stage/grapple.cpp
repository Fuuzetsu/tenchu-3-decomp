#include "actor_events.h"
#include "grapple.h"
#include "model_draw.h"

#define ITEM ((WorldItem *)data)

int cancelGrapple(WorldItem *item)
{
    Actor *actor = item->owner;
    if ((unsigned short)item->ownerAction != actor->action) {
        retireWorldItem(item);
        actor->lighting.rotation.x = 0.0f;
        return 1;
    }
    return 0;
}

void holdGrapple(void *data)
{
    WorldItem *head = ITEM;
    Actor *actor = ITEM->owner;
    if (cancelGrapple(ITEM))
        return;
    if (!(actor->stateFlags & 32) && !(actor->stateFlags & 16)) {
        retireWorldItem(ITEM);
        return;
    }
    drawItemModel(ITEM);
    drawTightGrapple(ITEM, head);
}

void settleGrapple(void *data)
{
    WorldItem *head = ITEM;
    if (cancelGrapple(ITEM))
        return;
    if (0.0f >= head->grapple.verticalDecay) {
        ITEM->flags |= ItemTriggered;
        setItemAction(ITEM, holdGrapple);
        head->grapple.draw = drawTightGrapple;
    }
    switch ((int)head->spawnMode) {
    case 0:
        head->grapple.sideDecay -= 1.2f;
        head->grapple.verticalDecay -= 0.6f;
        break;
    case 1:
        head->grapple.sideRipple = 0.24f;
        head->grapple.verticalRipple = 0.1f;
    case 2:
        head->grapple.sideDecay -= 0.01f;
        head->grapple.verticalDecay -= 0.03f;
        break;
    case 3:
        head->grapple.sideDecay -= 0.01f;
        head->grapple.verticalDecay -= 0.2f;
    }
    drawItemModel(ITEM);
    switch (head->spawnMode) {
    case 0:
        drawLooseGrapple(ITEM, head);
        break;
    case 1: case 2: case 3:
        drawCurvedGrapple(ITEM, head);
    }
}

void moveGrapple(void *data)
{
    WorldItem *head = ITEM;
    Vec4 direction;
    if (cancelGrapple(ITEM))
        return;
    addDisplacement(&ITEM->position, &ITEM->position, &ITEM->displacement);
    if (head->grappleTarget.y > head->launchPosition.y) {
        ITEM->flags |= ItemCanBounce;
        retireWorldItem(ITEM);
        return;
    }
    if (head->grappleTarget.y >= ITEM->position.y) {
        setItemAction(ITEM, settleGrapple);
        head->grapple.draw = head->spawnMode ? drawCurvedGrapple : drawLooseGrapple;
        playItemFlash(head, &head->grappleTarget);
    } else {
        ++head->grapple.points;
        copyVector(&ITEM->lighting.position, &ITEM->position);
        ITEM->lighting.position.w = 1.0f;
        switch (head->spawnMode) {
        case 1: case 2: case 3:
            offsetGrappleHead(ITEM, head);
        }
        copyVector(&direction, &ITEM->displacement);
        direction.y += head->grapple.sag;
        direction.w = 0.0f;
        // The final scale reads the original displacement again.
        scaleXYZ(&direction, &ITEM->displacement, -1.0f);
        directionAngles(&ITEM->lighting.rotation, &direction);
    }
    drawItemModel(ITEM);
    switch (head->spawnMode) {
    case 0:
        drawLooseGrapple(ITEM, head);
        break;
    case 1: case 2: case 3:
        drawCurvedGrapple(ITEM, head);
    }
}

void waitForGrappleEnd(void *data)
{
    cancelGrapple(ITEM);
}

void redrawGrapple(void *data)
{
    WorldItem *body = ITEM;
    WorldItem *cable = ITEM;
    cable->grapple.draw(body, cable);
}

void fireGrapple(WorldItem *item, const Vec4 *start, const Vec4 *target, float speed,
                 unsigned surface, int skipFlight)
{
    WorldItem *head = item;
    Vec4 difference, aim;
    float range;
    attachModel(&head->lighting, 0, 0, 0);
    copyVector(&item->launchPosition, start);
    copyVector(&head->position, start);
    copyVector(&item->grappleTarget, target);
    subtractPosition(&difference, target, start);
    normalizedVector(&aim, &difference);
    copyVector(&head->lighting.rotation, &head->owner->lighting.rotation);
    scaleXYZ(&head->displacement, &aim, speed);
    item->grapple.speed = speed;
    if (head->displacement.y != 0.0f)
        item->grapple.duration = difference.y / head->displacement.y;
    else if (head->displacement.x != 0.0f)
        item->grapple.duration = difference.x / head->displacement.x;
    else
        item->grapple.duration = FLOAT_COMPONENT(difference.z);
    item->grapple.points = 0;
    range = difference.x * difference.x + difference.z * difference.z;
    initGrappleCurve(item);
    if (!skipFlight) {
        head->alternate = redrawGrapple;
        setItemAction(head, moveGrapple);
        item->grapple.draw = item->spawnMode ? drawCurvedGrapple : drawLooseGrapple;
        playActorSound(53, head);
    } else {
        head->alternate = emptyTask;
        setItemAction(head, waitForGrappleEnd);
        head->flags |= ItemTriggered;
    }
}

int grappleAttached(WorldItem *item)
{
    return item->flags & ItemTriggered;
}

int grappleMissed(WorldItem *item)
{
    return item->flags & ItemCanBounce;
}

int grappleStatus(WorldItem *item)
{
    if (item->flags & RetireItem)
        return GrappleFailed;
    if (item->flags & ItemCanBounce)
        return GrappleFailed;
    if (item->flags & ItemTriggered)
        return GrappleAttached;
    return GrappleFlying;
}
