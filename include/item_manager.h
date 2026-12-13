#pragma once

#include "stage.h"

struct ItemShadow {
    Vec4 center;
    float riseX, riseZ, scale;
    short ready;
};

struct WorldItem : CollisionBody {
    unsigned flags;
    short phase;
    unsigned char unknownA6, unknownA7;
    Actor *owner;
    TaskCallback action, postAction;
    short unknownB4, joint, unknownB8, unknownBA;
    int areaLayer;
    ModelLighting lighting;
    unsigned char unknown258[0x30];
    ItemShadow shadow;
    unsigned char unknown2A8[0x18];
    short timer, unknown2C2;
    float heading;
    short unknown2C8, ringIndex;
    union { struct CompoundBody *compound; short alternateRingIndex; };
    unsigned char unknown2D0[4];
    short part;
    unsigned char unknown2D6[0x12];
};

struct ItemManager : Task {
    Task *first, *last, *available;
    short count, ringIndex;
    unsigned short phase, unknown32;
    unsigned char unknown34, frame, contactIndex, unknown37;
    void *timedSource;
    short time;
    unsigned short flags;
    WorldItem slots[64];
    unsigned char unknownBA40[0x1500];
    WorldItem *ring[16];
    short soundDelay[8];
};

extern ItemManager *itemManager;
int staggerItemContact(CollisionBody *body, signed char type, signed char shape);

enum WorldItemFlags {
    KeepItem = 1, RetireItem = 8, ItemInRing = 0x2000
};

struct ItemShadowQueue : Task {
    ItemShadow *entries[24];
    short count;
};

extern ItemShadowQueue *itemShadows;
extern unsigned itemRegionValue;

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
