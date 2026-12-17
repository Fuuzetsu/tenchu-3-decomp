#include "body_list.h"
#include "linkage.h"
#include "stage.h"

DATA_SECTION int contactIndex = 0;
DATA_SECTION int otherContactIndex = 0;

#define OVERLAP(a, b) cylindersOverlap(&(a)->position, (a)->height, (a)->radius, \
                                       &(b)->position, (b)->height, (b)->radius)

CollisionBody *findContact(CollisionBody *test, short *category)
{
    CollisionBody *current;
    float maxZ;
    contactQuery = test;
    contactIndex = 0;
    if (actorBodyCount) {
        maxZ = test->position.z + test->radius;
        for (contactIndex = 0; contactIndex < actorBodyCapacity; ++contactIndex) {
            current = actorBodies[contactIndex];
            if (!current)
                continue;
            if (current->position.z - current->radius > maxZ)
                break;
            if (OVERLAP(test, current)) {
                *category = current->category;
                return current;
            }
        }
    }
    contactQuery = 0;
    return 0;
}

CollisionBody *findOtherContact(CollisionBody *test, short *category)
{
    CollisionBody *current;
    float maxZ;
    otherContactQuery = test;
    otherContactIndex = 0;
    if (actorBodyCount) {
        maxZ = test->position.z + test->radius;
        for (otherContactIndex = 0; otherContactIndex < actorBodyCapacity; ++otherContactIndex) {
            current = actorBodies[otherContactIndex];
            if (!current)
                continue;
            if (current == test)
                continue;
            if (current->position.z - current->radius > maxZ)
                break;
            if (OVERLAP(test, current)) {
                *category = current->category;
                return current;
            }
        }
    }
    otherContactQuery = 0;
    return 0;
}

short contactCategory(CollisionBody *test, CollisionBody *body)
{
    if (body && OVERLAP(test, body))
        return body->category;
    return 0;
}

CollisionBody *contactPlayerOne(CollisionBody *test, short *category)
{
    if (playerActors[0]->stateFlags & StateWallCamouflage)
        return 0;
    *category = contactCategory(test, playerBodies[0]);
    if (*category)
        return playerBodies[0];
    return 0;
}

CollisionBody *contactPlayerTwo(CollisionBody *test, short *category)
{
    if (playerActors[1]->stateFlags & StateWallCamouflage)
        return 0;
    *category = contactCategory(test, playerBodies[1]);
    if (*category)
        return playerBodies[1];
    return 0;
}

int checkBodyParts(CollisionBody *test, CompoundBody *body)
{
    int i;
    CollisionBody *part;
    for (i = 0; i < 4; ++i) {
        part = body->parts[i];
        if (part && OVERLAP(test, part)) {
            test->source = part;
            test->contactType = 1;
            if (!(part->collisionFlags & 1)) {
                part->contact = test;
                part->unknown8b = 0;
            }
            return 1;
        }
    }
    return 0;
}

int bodySearchRange(int *start, int *end, float z)
{
    *start = 0;
    *end = actorBodyCount;
    return 1;
}
