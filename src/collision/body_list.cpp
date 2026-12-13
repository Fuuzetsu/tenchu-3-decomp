#include "block_pool.h"
#include "body_list.h"
#include "linkage.h"
#include "stage.h"

DATA_SECTION CollisionBody *playerBodies[2] = {};
DATA_SECTION CollisionBody *contactQuery = 0;
DATA_SECTION CollisionBody *otherContactQuery = 0;
DATA_SECTION CollisionBody **actorBodies = 0;
DATA_SECTION CollisionBody **secondaryBodies = 0;
DATA_SECTION short actorBodyCapacity = 0;
DATA_SECTION short actorBodyCount = 0;
DATA_SECTION short secondaryBodyCapacity = 0;
DATA_SECTION short secondaryBodyCount = 0;
DATA_SECTION CollisionBody stageContact;
DATA_SECTION float playerContactRange = 0.0f;
DATA_SECTION float actorContactRange = 0.0f;

enum { BodyListGrowth = 16 };

void initBodyLists()
{
    int n;
    Vec4 angles, start;
    resourcePool.allocate((void **)&actorBodies, BodyListGrowth * sizeof(CollisionBody *));
    for (n = 0; n < BodyListGrowth; ++n)
        actorBodies[n] = 0;
    actorBodyCapacity = BodyListGrowth;
    actorBodyCount = 0;
    resourcePool.allocate((void **)&secondaryBodies, BodyListGrowth * sizeof(CollisionBody *));
    for (n = 0; n < BodyListGrowth; ++n)
        secondaryBodies[n] = 0;
    secondaryBodyCapacity = BodyListGrowth;
    secondaryBodyCount = 0;
    contactQuery = 0;
    otherContactQuery = 0;
    playerBodies[0] = playerBodies[1] = 0;
    setOrigin(&start);
    setOrigin(&angles);
    initBody(&stageContact, &start, &angles, 10.0f, 100.0f, 25000);
    setContactRanges(0.0f, 0.0f);
}

void releaseBodyLists()
{
    if (secondaryBodies) {
        resourcePool.release((void **)&secondaryBodies);
        secondaryBodies = 0;
    }
    if (actorBodies) {
        resourcePool.release((void **)&actorBodies);
        actorBodies = 0;
    }
}

void setContactRanges(float playerRange, float actorRange)
{
    if (playerRange <= 50.0f)
        playerContactRange = 300.0f;
    else
        playerContactRange = playerRange;
    if (actorRange <= 50.0f)
        actorContactRange = 200.0f;
    else
        actorContactRange = actorRange;
}

void registerPlayer(Actor *actor, int player)
{
    playerBodies[player] = actor;
}

void unregisterPlayer(int player)
{
    playerBodies[player] = 0;
}

// Both lists keep an empty slot after the final entry.
#define INSERT_BODY(list, count, capacity, body)                                      \
    if ((capacity) <= (count) + 1) {                                                  \
        resourcePool.resize((void **)&(list), (capacity) * sizeof(CollisionBody *) +  \
                            BodyListGrowth * sizeof(CollisionBody *));                \
        newCount = (capacity) + BodyListGrowth;                                       \
        for (n = (capacity); n < newCount; ++n)                                       \
            (list)[n] = 0;                                                           \
        (capacity) = (short)newCount;                                                 \
    }                                                                                 \
    for (n = 0; n < (capacity); ++n) {                                                \
        if ((list)[n])                                                                \
            continue;                                                                 \
        (list)[n] = (body);                                                           \
        break;                                                                        \
    }                                                                                 \
    ++(count)

#define REMOVE_BODY(list, count, capacity, body)                       \
    for (i = 0; i < (capacity); ++i) {                                 \
        if ((list)[i] != (body))                                       \
            continue;                                                  \
        (list)[i] = 0;                                                 \
        if (i < (capacity) - 1) {                                      \
            for (next = i + 1; next < (capacity); ++next) {            \
                moved = (list)[next];                                  \
                if (!moved)                                            \
                    break;                                             \
                (list)[next] = 0;                                      \
                (list)[next - 1] = moved;                              \
            }                                                          \
        }                                                              \
        --(count);                                                     \
        break;                                                         \
    }

// The small-list path performs just one forward pass, even with three entries.
#define ORDER_NEIGHBORS(list, count, index)                             \
    for (index = 0; index < (count) - 1; ++index) {                    \
        if ((list)[index]->position.z > (list)[index + 1]->position.z) { \
            moved = (list)[index];                                     \
            (list)[index] = (list)[index + 1];                         \
            (list)[index + 1] = moved;                                 \
        }                                                              \
    }

int registerActor(CollisionBody *actor)
{
    int newCount, n;
    INSERT_BODY(actorBodies, actorBodyCount, actorBodyCapacity, actor);
    return 1;
}

void unregisterActor(CollisionBody *actor)
{
    int i, next;
    CollisionBody *moved;
    if (!actorBodies)
        return;
    REMOVE_BODY(actorBodies, actorBodyCount, actorBodyCapacity, actor);
}

int registerSecondaryBody(CollisionBody *body)
{
    int newCount, n;
    CollisionBody *moved;
    INSERT_BODY(secondaryBodies, secondaryBodyCount, secondaryBodyCapacity, body);
    if (secondaryBodyCapacity) {
        if (secondaryBodyCount <= 3 || !secondaryBodyCount) {
            ORDER_NEIGHBORS(secondaryBodies, secondaryBodyCount, n);
        } else {
            heapSortBodies(secondaryBodies, secondaryBodyCount - 1);
        }
    }
    return 1;
}

void unregisterSecondaryBody(CollisionBody *body)
{
    int i, next;
    CollisionBody *moved;
    REMOVE_BODY(secondaryBodies, secondaryBodyCount, secondaryBodyCapacity, body);
}

void sortActorBodies()
{
    if (!actorBodyCapacity)
        return;
    if (actorBodyCount <= 3 || !actorBodyCount)
        orderSmallBodyList();
    else
        heapSortBodies(actorBodies, actorBodyCount - 1);
}

void orderSmallBodyList()
{
    int i;
    CollisionBody *moved;
    ORDER_NEIGHBORS(actorBodies, actorBodyCount, i);
}

void heapSortBodies(CollisionBody **list, int last)
{
    int bottom = last / 2 + 1;
    int tail = last;
    CollisionBody *actor;
    while (bottom > 0) {
        --bottom;
        siftBodies(list, tail, bottom);
    }
    while (tail > 0) {
        actor = list[0];
        list[0] = list[tail];
        list[tail] = actor;
        --tail;
        siftBodies(list, tail, bottom);
    }
}

void siftBodies(CollisionBody **list, int last, int root)
{
    int child = root << 1;
    CollisionBody *temp;
    while (child <= last) {
        if (child < last && FLOAT_COMPONENT(list[child + 1]->position.z) > list[child]->position.z)
            ++child;
        if (list[root]->position.z >= list[child]->position.z)
            break;
        temp = list[root];
        list[root] = list[child];
        list[child] = temp;
        root = child;
        child = root << 1;
    }
}
