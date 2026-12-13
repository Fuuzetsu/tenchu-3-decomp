#pragma once

#include "stage.h"
#include "motion_trail.h"

struct ItemShadow {
    Vec4 center;
    float riseX, riseZ, scale;
    short ready;
};

struct WorldItem;
typedef void (*DrawGrapple)(WorldItem *item, WorldItem *hook);

struct WorldItem : CollisionBody {
    union { unsigned flags; short lowFlags; };
    short phase;
    signed char spawnMode;
    unsigned char ripplePhase;
    Actor *owner;
    TaskCallback action, postAction;
    short ownerAction, joint, floorTimer, unknownBA;
    int areaLayer;
    union {
        ModelLighting lighting;
        struct {
            struct Karyu *ring;
            union { short arm, remaining; };
            short elapsed;
        } areaEffect;
        struct {
            Vec4 step, direction;
            float distance;
        } shot;
        struct {
            int index, ready;
            struct StagePickupList *fixed;
            struct StageBundleList *bundles;
        } placements;
        struct {
            int codes[MaxCarriedTypes], counts[MaxCarriedTypes];
            int size, index;
        } scattered;
    };
    Vec4 displacement;
    union { Vec4 surfaceNormal, grappleTarget; };
    float speed;
    unsigned char unknown27C[12];
    ItemShadow shadow;
    union {
        Vec4 velocity, previousPosition, launchPosition;
        ActorAttachment *equipment;
        struct { WorldItem *parentItem; float targetSpin, spin; short spinTime; };
    };
    union {
        struct {
            union { float bounceSpeed, fuseHeight, arcFrames, travelDistance, turnStep; };
            union { float riseDistance, verticalSpeed, arcAngle; };
            union {
                struct {
                    short timer;
                    union { short flashTime, actionTime; };
                };
                float verticalDrift;
            };
            union { float heading, travelScale, gravity, fallSpeed; };
            union {
                struct {
                    short traceNext;
                    union { short ringIndex; unsigned short contents; };
                };
                int actionState;
                CollisionBody *hitBody;
                Actor *trappedActor;
                float scatterAngle, initialYaw;
            };
            union {
                struct CompoundBody *compound;
                short alternateRingIndex, variant;
                unsigned short quantity;
            };
            int settledCount;
            short part, scatterMode;
            unsigned char unknown2D8[0x10];
        };
        struct {
            Vec4 anchor;
            float frames, interval, phase, phaseY;
            float lateral, lift, frequency, terminalPhase;
        } reel;
        struct {
            float sideStep, sideDecay, side;
            float verticalStep, verticalDecay, sag;
            float sideRipple, verticalRipple;
            float duration, speed;
            DrawGrapple draw;
            short points, waveFrame;
        } grapple;
    };
};

struct ItemManager : Task {
    Task *first, *last, *available;
    short count, ringIndex;
    unsigned short phase;
    short riceColor;
    signed char usesThisFrame;
    unsigned char frame, contactIndex, floorChecked;
    void *timedSource;
    short time;
    unsigned short flags;
    WorldItem slots[64];
    MotionTrail trails[16];
    WorldItem *ring[16];
    short soundDelay[8];
};

extern ItemManager *itemManager;
int staggerItemContact(CollisionBody *body, signed char type, signed char shape);

enum WorldItemFlags {
    KeepItem = 1, SkipItemModelRelease = 2, ActiveItem = 4, RetireItem = 8,
    FallenItem = 0x10, ItemReserved = 0x20, ItemRegistered = 0x40, ItemNoticeable = 0x80,
    ItemInFlight = 0x100, IgnoreItemOwner = 0x200, ItemCanBounce = 0x400,
    NoItemShadow = 0x800, ItemAttached = 0x1000, ItemInRing = 0x2000, ItemTriggered = 0x4000, ItemCulled = 0x8000,
    ItemConsumed = 0x10000, ItemOnSpecialFloor = 0x20000, ItemOnSpecialWall = 0x40000,
    ItemHasFuse = 0x80000, ItemFlashed = 0x80000, FromLoadout = 0x100000
};

struct ItemShadowQueue : Task {
    ItemShadow *entries[24];
    short count;
};

extern ItemShadowQueue *itemShadows;

ItemManager *startItemManager();
void updateItemManager(void *data);
void drawItemManager(void *data);
void updateRemoteItemManager(void *data);
Task *allocateWorldItem(TaskCallback update, TaskCallback draw, unsigned short flags);
void releaseWorldItem(Task *task);
short trackWorldItem(WorldItem *item);
void untrackWorldItem(WorldItem *item, short index);
void setItemEffect(short duration, void *source);
short itemEffectActive();
int itemAlertSoundActive();
int playItemSound(CollisionBody *source, unsigned short sound, short channel, short delay);
int playItemAlert(CollisionBody *source, short alternate);

ItemShadowQueue *startItemShadows();
void drawItemShadows(void *data);
void initItemShadow(ItemShadow *shadow, const Vec4 *position, float scale);
int itemShadowSpace();
void enqueueItemShadow(ItemShadow *shadow);
int projectItemShadow(WorldItem *item);
int reuseItemShadow(WorldItem *item);

enum { NoticeableItemCapacity = 30 };
extern int noticeableItemCount;
extern CollisionBody *noticeableItems[NoticeableItemCapacity];
int registerNoticeableItem(CollisionBody *item);
void unregisterNoticeableItem(CollisionBody *item);
int collectNoticeableItems(CollisionBody ***out, Actor *actor, float rangeSquared);
void resetNoticeableItems();
int facingObject(Actor *actor, CollisionBody *object, float limit);

void initWorldItem(WorldItem *item, const Vec4 *position, int category, unsigned flags);
void activateWorldItem(WorldItem *item);
void setItemAction(WorldItem *item, TaskCallback action);
void setItemOwnerAction(WorldItem *item, short action);
void registerWorldItem(WorldItem *item);
void unregisterWorldItem(WorldItem *item);
void makeItemNoticeable(WorldItem *item);
void stopItemNotice(WorldItem *item);
void retireWorldItem(WorldItem *item);
void shutdownWorldItem(void *data);
void updateWorldItem(void *data);

WorldItem *nextActiveMarker(WorldItem *previous);
void dropAttachedBait(ModelLighting *model);
void removeAttachedItems(ModelLighting *model);
void removeItemsByModel(unsigned char id);
void removeItemsByCode(int code);
void detachWorldItem(WorldItem *item, int joint);
void dropWorldItem(WorldItem *item);
void placeWorldItem(WorldItem *item, const Vec4 *position);
void updateDroppedItem(void *data);
void updatePlacedItem(void *data);

void flashItemKey(WorldItem *item);
int worldItemVisible(WorldItem *item);
void drawItemModel(WorldItem *item);
void drawWorldItem(void *data);
void drawWorldKey(void *data);
