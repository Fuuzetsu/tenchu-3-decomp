#pragma once

#include "stage.h"

enum BeeFlags {
    BeeReady = 1, BeeVisible = 2, BeeRegistered = 8
};

enum HiveFlags {
    HiveAttacked = 1, HiveHidden = 2, HiveRegistered = 4
};

struct BeeHive;

struct Bee : CollisionBody {
    ModelLighting model;
    Vec4 center;
    short phase, flightPhase;
    unsigned short flags;
    short index;
    int unknown250;
    BeeHive *hive;
    float turnStep, angle, riseStep, riseAngle;
    float remaining, radiusXZ, radiusY;
    short flight, unknown276;
};

struct BeeHive : CollisionBody {
    ModelLighting model;
    Bee bees[5];
    short phase;
    unsigned short flags;
    float alertTime;
    Actor *target;
    float scale;
    short scaleDelay, activeBee;
    float baseHeight, shakeAngle, shakeTime;
    Vec4 *sites;
    short siteCount, site;
    short soundDelay, unknownEba;
};

extern Vec4 stage3HiveSites[2], stage6HiveSites[1];

void registerBee(Bee *bee);
void unregisterBee(Bee *bee);
void beeDestination(Bee *bee, Vec4 *point);
void drawBee(Bee *bee);
int steerBee(Bee *bee, const Vec4 *point);
int circleHive(Bee *bee);
int loopBee(Bee *bee);
void flyAroundHive(void *data);
void chaseHiveTarget(void *data);
void loadBee(void *data);

void registerHive(BeeHive *hive);
void unregisterHive(BeeHive *hive);
int hiveInRange(BeeHive *hive);
int selectHiveSite(BeeHive *hive);
void drawHive(BeeHive *hive);
void releaseHive(void *data);
void redrawHive(void *data);
int hitHive(BeeHive *hive);
void updateHive(void *data);
void waitForHive(void *data);
void loadHive(void *data);
BeeHive *createHive(Vec4 *sites, short count);
BeeHive *startStageHives();
