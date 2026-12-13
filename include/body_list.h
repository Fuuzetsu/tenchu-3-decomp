#pragma once

#include "collision.h"

struct Actor;
void initBodyLists();
void releaseBodyLists();
void setContactRanges(float playerRange, float actorRange);
extern CollisionBody *playerBodies[2], *contactQuery, *otherContactQuery;
extern CollisionBody **actorBodies, **secondaryBodies;
extern short actorBodyCount, secondaryBodyCount, actorBodyCapacity, secondaryBodyCapacity;
extern CollisionBody stageContact;
extern float playerContactRange, actorContactRange;

void registerPlayer(Actor *actor, int player);
void unregisterPlayer(int player);
int registerActor(CollisionBody *actor);
void unregisterActor(CollisionBody *actor);
int registerSecondaryBody(CollisionBody *body);
void unregisterSecondaryBody(CollisionBody *body);
void sortActorBodies();
void heapSortBodies(CollisionBody **list, int last);
void siftBodies(CollisionBody **list, int last, int root);
void orderSmallBodyList();

int cylindersOverlap(const Vec4 *a, float heightA, float radiusA,
                     const Vec4 *b, float heightB, float radiusB);
int segmentBoundsOverlap(const Vec4 *base, float height, float radius,
                         const Vec4 *start, const Vec4 *end, float segmentRadius);
int sphereOverlapsBody(const Vec4 *base, float height, float radius,
                       const Vec4 *center, float unusedHeight, float sphereRadius);

CollisionBody *findContact(CollisionBody *test, short *category);
CollisionBody *findOtherContact(CollisionBody *test, short *category);
short contactCategory(CollisionBody *test, CollisionBody *body);
CollisionBody *contactPlayerOne(CollisionBody *test, short *category);
CollisionBody *contactPlayerTwo(CollisionBody *test, short *category);

struct CompoundBody : CollisionBody {
    unsigned flags;
    short phase;
    unsigned char unknownA6[0x1a];
    CollisionBody *parts[4];
};

void startBodyContacts();
void stopBodyContacts();
void updateBodyContacts(void *task);
void resetBodyContacts();
void clearBodyContact(CollisionBody *body);
void detectBodyContacts();
int bodySearchRange(int *start, int *end, float z);
int checkBodyParts(CollisionBody *test, CompoundBody *body);
