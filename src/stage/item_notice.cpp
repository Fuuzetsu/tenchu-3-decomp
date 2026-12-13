#include "body_list.h"
#include "enemy.h"
#include "item_manager.h"
#include "linkage.h"

DATA_SECTION int noticeableItemCount = 0;
DATA_SECTION CollisionBody *noticeableItems[NoticeableItemCapacity] = {};
DATA_SECTION CollisionBody *nearbyItems[NoticeableItemCapacity] = {};

// The caller sees -1 even when the entry was added.
int registerNoticeableItem(CollisionBody *item)
{
    if (noticeableItemCount >= NoticeableItemCapacity)
        return -1;
    int result = registerActor(item);
    if (result == 1) {
        noticeableItems[noticeableItemCount] = item;
        ++noticeableItemCount;
    }
    return -1;
}

void unregisterNoticeableItem(CollisionBody *item)
{
    int i, checked = 0, j;
    // Retail scans the entire array and leaves the tail in place after a shift.
    for (i = 0; i < NoticeableItemCapacity; ++i) {
        if (noticeableItems[i] == item) {
            noticeableItems[i] = 0;
            --noticeableItemCount;
            for (j = i; j < NoticeableItemCapacity - 1; ++j)
                noticeableItems[j] = noticeableItems[j + 1];
        }
    }
    unregisterActor(item);
}

int collectNoticeableItems(CollisionBody ***out, Actor *actor, float rangeSquared)
{
    int i, total = 0;
    float distance;
    CollisionBody *candidate;
    if (noticeableItemCount == 0)
        return 0;
    for (i = 0; i < noticeableItemCount; ++i) {
        candidate = noticeableItems[i];
        distance = distanceSquared(&candidate->position, &actor->position);
        if (rangeSquared >= distance) {
            nearbyItems[total] = candidate;
            candidate->queryDistanceSquared = distance;
            ++total;
        }
    }
    *out = nearbyItems;
    return total;
}

void resetNoticeableItems()
{
    noticeableItemCount = 0;
}

// Only the model yaw is wrapped. Keep the original discontinuity at the seam.
int facingObject(Actor *actor, CollisionBody *object, float limit)
{
    int seen = 0;
    float angle;
    if (!object)
        return seen;
    angle = headingTo(&object->position, &actor->position);
    if (limit > absoluteValue(angle - wrapAngle(actor->lighting.rotation.y)))
        seen = 1;
    return seen;
}

int findNearbyObject(Vec4 *out, Actor *actor)
{
    struct {
        float nearest;
        int found;
        CollisionBody **objects;
        int count, i;
        CollisionBody *object;
    } s;
    s.objects = 0;
    s.object = 0;
    s.found = 0;
    s.nearest = 1000000.0f;
    if (actor->unknown542)
        return s.found;
    s.count = collectNoticeableItems(&s.objects, actor, 640000.0f);
    for (s.i = 0; s.i < s.count; ++s.i) {
        s.object = *s.objects++;
        if (150.0f > absoluteValue(s.object->position.y - actor->position.y) &&
            s.nearest > s.object->queryDistanceSquared &&
            facingObject(actor, s.object, 1.3962635f) && canSeeObject(actor, s.object)) {
            copyVector(out, &s.object->position);
            s.nearest = s.object->queryDistanceSquared;
            s.found = 1;
        }
    }
    return s.found;
}
