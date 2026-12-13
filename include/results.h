#pragma once

#include "draw_packets.h"

struct MissionStats {
    unsigned time, collectedFunds;
    unsigned short stealthKills;
    unsigned short regularKills;
    unsigned short innocentsKilled;
    unsigned short timesSpotted;
    unsigned short character;
    unsigned short stealthGauge, displayedGauge;
    unsigned short scoreBonuses;
    unsigned short penaltyCount;
    unsigned short unknown1a;
};

extern MissionStats missionStats[2];

void drawScore(SpritePacket *sprite, int x, int y, short width, short height, int score);
void drawDigit(SpritePacket *sprite, int x, int y, short width, short height, int digit);
void recordMissionTime(int player);
int missionScore(int player);
void drawMenuDigit(SpritePacket *sprite, int x, int y, int digit);

struct ResultTask;
ResultTask *openResults(unsigned *choice, int player);
void updateResults(void *data);
void updateStage28Results(void *data);

void drawFunds(int x, int y, short width, short height, int amount);
