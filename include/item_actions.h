#pragma once

#include "body_list.h"
#include "item_manager.h"

enum ItemActionSlot { ItemHeld, ItemReleased, ItemObstacle, ItemGround };

struct ItemDefinition {
    unsigned legacyOffset;
    TaskCallback *actions;
};

extern ItemDefinition itemDefinitions[60];

void holdWorldItem(void *data);
void throwWorldItem(void *data);
void bounceWorldItem(void *data);
void settleWorldItem(void *data);
void throwIronSpike(void *data);
void launchHook(void *data);
void stopHook(void *data);
void tossPotion(void *data);
void landPotion(void *data);
void throwShuriken(void *data);
void deflectShuriken(void *data);
void landShuriken(void *data);
void throwNeedle(void *data);
void deflectNeedle(void *data);
void landNeedle(void *data);
void fireBlowpipe(void *data);
void scatterCaltrop(void *data);
void bounceCaltrop(void *data);
void landCaltrop(void *data);
void throwGrenade(void *data);
void bounceGrenade(void *data);
void landGrenade(void *data);
void placeExplosive(void *data);
void armMine(void *data);
void throwSmokeBomb(void *data);
void bounceSmokeBomb(void *data);
void landSmokeBomb(void *data);
void throwBait(void *data);
void bounceBait(void *data);
void landBait(void *data);
void placeColoredRice(void *data);
void landColoredRice(void *data);
void landKey(void *data);
void updateRevivalContact(void *data);
void useRevivalItem(void *data);
void bounceRevivalItem(void *data);
void landRevivalItem(void *data);
void throwSpreadShot(void *data);
void hitSpreadShot(void *data);
void tossDogWhistle(void *data);
void landDogWhistle(void *data);
void tossMagazine(void *data);
void bounceMagazine(void *data);
void landMagazine(void *data);
void fireBambooGun(void *data);
CollisionBody *attachPinwheel(WorldItem *item);
void movePinwheel(WorldItem *item);
void launchPinwheel(void *data);
void bouncePinwheel(void *data);
void landPinwheel(void *data);
void placeTrap(void *data);
void openTrap(void *data);
void launchFireworks(void *data);
void breakEgg(void *data);
void placePowderBox(void *data);
void armPowderBox(void *data);
void throwFlashBomb(void *data);
void landFlashBomb(void *data);
void hitDart(void *data);

WorldItem *spawnItemByCode(Actor *owner, int code, int mode);
WorldItem *spawnItemVariant(Actor *owner, int id, int mode, short variant);
WorldItem *spawnItem(Actor *owner, int id, int mode);
void setupWorldItem(void *data);
void setupRevivalItem(void *data);
void releaseHeldItem(void *data);
void resetHookState(WorldItem *item);
void applyRiceColor(ModelLighting *model);
void advanceRiceColor();
WorldItem *createPinwheelBlade(WorldItem *item);
void setupPinwheelBlade(void *data);
void updatePinwheelBlade(void *data);
void drawPinwheelBlade(void *data);
void drawAttachedBlade(void *data);
void drawFreeBlade(void *data);
void drawHeldBlade(void *data);

void itemHeading(Vec4 *direction, float heading);
void aimThrownItem(WorldItem *item, Vec4 *direction, float heading);
int traceItemAim(WorldItem *item, Vec4 *out, float range);
void aimDart(WorldItem *item, Vec4 *target);
void aimProjectile(WorldItem *item, Vec4 *target, float speed);
void aimPinwheel(WorldItem *item, Vec4 *direction, float heading);
float turnItemFromSurface(WorldItem *item, Vec4 *direction);
float itemPower(Actor *actor);
int itemShuttingDown(WorldItem *item);
int checkItemFloor(const Vec4 *position, float *height);
int traceItemStep(WorldItem *item, const Vec4 *delta, Vec4 *out);
void playItemFlash(CollisionBody *body, Vec4 *position);
float itemPulse(int frame);

enum ItemImpact { ItemHitWall = 1, ItemHitFloor = 2, ItemHitCeiling = 4 };
int moveWorldItem(WorldItem *item, const Vec4 *delta, Vec4 *out, Vec4 *normal,
                  float offset, short *flags);

void giveWorldItem(WorldItem *item, Actor *owner, ModelLighting *model);
int itemOwnerMovedOn(WorldItem *item);
int checkItemSupport(WorldItem *item);
void waitToReplaceItem(void *data);
void waitToTossBait(void *data);
void tossBaitAside(void *data);
void reserveWorldItem(WorldItem *item, Actor *owner, ModelLighting *model, int toss);
void discardBait(WorldItem *item, Actor *owner, ModelLighting *model);
void spinDroppedItem(void *data);
void resolveItemMovement(WorldItem *item);
void bounceDroppedItem(void *data);

CollisionBody *itemContactSource(WorldItem *item);
void startItemExplosion(CollisionBody *source, Vec4 *position);
void explodePinwheel(void *data);
void checkPinwheelTrigger(void *data);
void updateSmokeBomb(void *data);
void explodeGrenade(void *data);
void updateGrenadeTimer(void *data);
void startGrenadeTimer(WorldItem *item);
float itemRebound(float speed);
int deflectItem(WorldItem *item);

void moveBait(WorldItem *item);
int summonDog(const Vec4 *position);
void updateDogWhistle(void *data);

struct CaltropGroup : CompoundBody {
    Actor *owner;
    ModelLighting *model;
    int mode, released;
    float angle;
    int nextPart, expected, registered;
};

CaltropGroup *createCaltropGroup(Actor *owner, ModelLighting *model, int mode);
void updateCaltropGroup(void *data);

int itemPlacementBlocked(WorldItem *item, const Vec4 *step);
int findPlacementFloor(WorldItem *item, const Vec4 *position, float *height);
float itemBlastDamage(const Vec4 *position, float bodyRadius, const CollisionBody *source);
int tryPlaceItem(WorldItem *item);
void alertOnPickup(Actor *actor);
void collectWorldItem(Actor *actor, WorldItem *item);
void standingPickup(Actor *actor);
void lowPickup(Actor *actor);
void selectPickup(Actor *actor);
void playerEatBait(Actor *actor);
int classifyItemContact(Actor *actor, CollisionBody *body);
int canEatBait(Actor *actor);
extern int baitFrames[4];
void eatBaitAction(Actor *actor);
int selectBundleItem(Actor *actor, WorldItem *item);
int pickupRestriction(int character);
int canPickUpItem(Actor *actor, WorldItem *item);
void reserveEquipment(WorldItem *item, Actor *actor);

void drawSpinningItem(void *data);
void redrawSpinningItem(void *data);
void drawNeedle(void *data);
void drawDart(void *data);
void redrawDart(void *data);
void moveShuriken(WorldItem *item, const Vec4 *step);
void moveNeedle(WorldItem *item, const Vec4 *step);
void moveMagazine(WorldItem *item, const Vec4 *step);
int checkMagazineContact(WorldItem *item);

struct SpreadGroup : CollisionBody {
    unsigned flags;
    short phase, unknownA6;
    Actor *owner;
    unsigned char unknownAC[0x14];
    WorldItem *shots[8];
    float angle;
    short count, needles;
};

void flashProjectile(WorldItem *item);
unsigned short actionItem(Actor *actor);
SpreadGroup *createSpreadGroup(Actor *owner, int code);
void updateSpreadGroup(void *data);
void drawSpreadShot(void *data);
void redrawSpreadShot(void *data);

WorldItem *createKaryuContact(Actor *actor);
void updateKaryuContact(void *data);
WorldItem *createKekkaiContact(Actor *actor);
void updateKekkaiContact(void *data);
WorldItem *createRangedShot(Actor *actor, const Vec4 *position);
void updateRangedShot(void *data);
