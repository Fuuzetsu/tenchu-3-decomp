#include "body_list.h"
#include "linkage.h"
#include "skill_demo.h"
#include "stage.h"

DATA_SECTION Task *bodyContactTask = 0;
void beginContactPass();

void startBodyContacts()
{
    // The retail request is four bytes. The block allocator rounds it up
    // to a full 256-byte block, leaving room for the scheduler header.
    Task *task = createTask(updateBodyContacts, -32760, 4, "EHtTMan");
    bodyContactTask = task;
    initBodyLists();
}

void stopBodyContacts()
{
    destroyTask(bodyContactTask);
    releaseBodyLists();
    bodyContactTask = 0;
}

void updateBodyContacts(void *task)
{
    if (demoFlags & 1)
        return;
    beginContactPass();
    resetBodyContacts();
    if (!(controlLocks & 8))
        detectBodyContacts();
}

void resetBodyContacts()
{
    int i;
    CollisionBody *body;
    sortActorBodies();
    body = playerBodies[0];
    if (body)
        clearBodyContact(body);
    body = playerBodies[1];
    if (body)
        clearBodyContact(body);
    if (actorBodyCount)
        for (i = 0; i < actorBodyCount; ++i)
            clearBodyContact(actorBodies[i]);
}

void clearBodyContact(CollisionBody *body)
{
    body->source = 0;
    body->contact = 0;
}
