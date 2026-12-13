#include "actor_events.h"
#include "camera_control.h"
#include "explosion.h"
#include "fireworks.h"
#include "item_actions.h"
#include "screen.h"

#define ITEM ((WorldItem *)data)
#define COLOR(color, r, g, b, a) \
    (color).x = r;               \
    (color).y = g;               \
    (color).z = b;               \
    (color).w = a

void launchFireworks(void *data)
{
    struct {
        Vec4 firstMid, firstStart, secondEnd, firstEnd, secondMid, secondStart;
        CollisionResult hit;
        int padding;
        WorldItem *rocket;
    } s;
    s.rocket = ITEM;
    switch (ITEM->phase) {
    case 0:
        s.rocket->radius = 10.0f;
        s.rocket->lighting.position.w = 1.0f;
        copyVector(&s.rocket->position, &s.rocket->lighting.position);
        s.rocket->position.y -= 120.0f;
        zeroVector(&s.rocket->velocity);
        s.rocket->velocity.y = -40.0f;
        s.rocket->riseDistance = 0.0f;
        ++ITEM->phase;
        s.rocket->actionTime = gameFlags & Timing50Hz ? 150 : 180;
    case 1:
        if (--s.rocket->actionTime < 0) {
            createFireworkTrail(&s.rocket->lighting.position, 20);
            s.rocket->bodyType = 0;
            s.rocket->shape = 2;
            s.rocket->collisionFlags |= 5;
            s.rocket->damageFlags = 0x800003;
            s.rocket->radius = 60.0f;
            s.rocket->height = -20.0f;
            s.rocket->damage = 40.0f;
            registerWorldItem(ITEM);
            playActorSound(76, s.rocket);
            ++ITEM->phase;
        }
        break;
    case 2:
        if (traceBody(s.rocket, &s.rocket->velocity, &s.hit, 0x40000, 0)) {
            ITEM->phase = 10;
            s.rocket->actionTime = gameFlags & Timing50Hz ? 8 : 10;
            break;
        }
        s.rocket->position.y += s.rocket->velocity.y;
        s.rocket->riseDistance += absoluteValue(s.rocket->velocity.y);
        if (s.rocket->riseDistance > 3000.0f)
            ITEM->phase = 3;
        break;
    case 3:
        setItemEffect((gameFlags & Timing50Hz ? 50 : 60) * 5, &s.rocket->position);
        COLOR(s.firstStart, 128.0f, 0.0f, 0.0f, 255.0f);
        COLOR(s.firstMid, 0.0f, 128.0f, 0.0f, 255.0f);
        COLOR(s.firstEnd, 16.0f, 32.0f, 64.0f, 0.0f);
        COLOR(s.secondStart, 32.0f, 32.0f, 148.0f, 0.0f);
        COLOR(s.secondMid, 148.0f, 16.0f, 148.0f, 255.0f);
        COLOR(s.secondEnd, 64.0f, 120.0f, 16.0f, 0.0f);
        createFirework(300, &s.rocket->position, &s.firstStart, &s.firstMid, &s.firstEnd, 80.0f, 40.0f, 800.0f);
        createFirework(200, &s.rocket->position, &s.secondStart, &s.secondMid, &s.secondEnd, 100.0f, 20.0f, 100.0f);
        unregisterWorldItem(ITEM);
        copyVector(&s.rocket->position, &s.rocket->lighting.position);
        playActorSound(77, s.rocket);
        ITEM->phase = 20;
        break;
    case 10:
        // A blocked ascent switches from the travelling body to a stationary contact.
        unregisterWorldItem(ITEM);
        s.rocket->bodyType = 0;
        s.rocket->shape = 2;
        s.rocket->collisionFlags |= 5;
        s.rocket->damageFlags = 0xcf0003;
        s.rocket->radius = 100.0f;
        s.rocket->height = -180.0f;
        s.rocket->damage = 70.0f;
        copyVector(&s.rocket->velocity, &s.rocket->position);
        registerWorldItem(ITEM);
        shakeCamera(-1, 2, 0, &s.rocket->velocity);
        playItemSound(ITEM, 28, 0, 10);
        startExplosion(&s.rocket->velocity);
        recordNoise(&s.rocket->velocity, 6250000.0f);
        s.rocket->position.y -= s.rocket->height;
        ++ITEM->phase;
    case 11:
        staggerItemContact(ITEM, 0, 2);
        if (--s.rocket->actionTime < 0)
            ITEM->phase = 20;
        break;
    case 20:
        ITEM->lighting.lightScale.w -= gameFlags & Timing50Hz ? 1.68f : 1.4f;
        if (10.0f > ITEM->lighting.lightScale.w)
            retireWorldItem(s.rocket);
        ++s.rocket->actionTime;
        if (!(s.rocket->actionTime % 4))
            return;
    }
    drawItemModel(ITEM);
}
