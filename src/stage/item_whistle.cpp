#include "enemy.h"
#include "item_actions.h"
#include "item_flight.h"
#include "screen.h"

int summonDog(const Vec4 *position)
{
    if (spawnEnemy(10, 63, 0.0f, position)) {
        stageActors.dogTimer = gameFlags & Timing50Hz ? 2000 : 2400;
        stageActors.dogActive = 1;
        return 1;
    }
    return 0;
}

#define ITEM ((WorldItem *)data)
#define GROUND landDogWhistle
#define OBSTACLE bounceWorldItem
#define FLAG_OWNER s.body

void updateDogWhistle(void *data)
{
    WorldItem *whistle = ITEM;
    if (whistle->actionTime > 0)
        --whistle->actionTime;
    else if (!stageActors.dogActive) {
        summonDog(&ITEM->lighting.position);
        retireWorldItem(ITEM);
        spawnChangeEffect(&ITEM->lighting.position, gameFlags & Timing50Hz ? 25 : 30);
    }
}

void tossDogWhistle(void *data)
{
    struct {
        int hit;
        Vec4 next;
        Actor *owner;
        float heading;
        WorldItem *body;
    } s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        s.body->speed = gameFlags & Timing50Hz ? 7.2f : 6.0f;
        s.heading = turnHeading(ITEM->owner->rotation.y, 0.05235988f);
        s.body->lighting.rotation.y = turnHeading(s.heading, 1.5707964f);
        s.body->lighting.rotation.x = 0.0f;
        itemHeading(&s.body->velocity, s.heading);
        s.body->displacement.y = -9.0f;
        s.body->displacement.w = 0.0f;
        s.body->postAction = updateDogWhistle;
        s.body->actionTime = gameFlags & Timing50Hz ? 16 : 20;
        ++ITEM->phase;
        s.body->timer = 0;
    }
    START_ITEM_STEP(ITEM, s.body, s.owner, s.next)
#define RATE_ADJUSTED_DRAG
#include "item_arc_step.inl"
#undef RATE_ADJUSTED_DRAG
}

void landDogWhistle(void *data)
{
    struct {
        int hit;
        WorldItem *body;
    } s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        if (!s.body->timer++)
            s.body->bounceSpeed = -2.0f;
        if (s.body->timer < 2) {
            ITEM->speed = gameFlags & Timing50Hz ? 2.4f : 2.0f;
            ITEM->displacement.y = s.body->bounceSpeed;
            s.body->bounceSpeed *= 0.6f;
            ITEM->displacement.w = 0.0f;
            ++ITEM->phase;
        } else {
            ITEM->phase = 2;
            drawItemModel(ITEM);
            return;
        }
        break;
    case 2:
        s.body->postAction = emptyTask;
        s.body->actionTime = 0;
        activateWorldItem(ITEM);
        registerWorldItem(ITEM);
        ++ITEM->phase;
    case 3:
        staggerItemContact(ITEM, 2, 0);
        drawItemModel(ITEM);
        return;
    }
    STEP_ITEM_XZ(ITEM, s.body);
#include "item_arc_step.inl"
}
