#pragma once

#include "sprite.h"
#include "task.h"

struct MatchPanel : Task {
    int *result;
    union { int hold, verdict; };
    int phase;
    short frames;
    signed char round;
    unsigned char unknown2f;
    RectPacket shade;
};

struct MatchBanner : MatchPanel {
    SpritePacket labels[4];
};

struct OnlineMatchPanel : MatchPanel {
    SpritePacket labels[10];
    int noticeResult;
    int choice, remoteChoice, confirmed, remoteConfirmed;
    RectPacket cursor[2];
    int unknown354, pulse, remotePulse;
};

extern int versusLayer, missionLayer, roundLayer;
extern SpriteLayout versusBannerArt[], missionArt[], roundArt[], onlineVersusArt[], onlineMissionArt[];

MatchBanner *startVersusIntro(int *done);
MatchBanner *startVersusVerdict(int *done);
MatchPanel *startVersusResults(int *result);
MatchBanner *startMissionIntro(int *done);
MatchPanel *startMissionVerdict(int *result, int verdict);
MatchBanner *startRoundIntro(int *done, signed char round);
MatchBanner *startTimeUp(int *done);

void updateVersusIntro(void *data);
void drawVersusIntro(void *data);
void updateVersusVerdict(void *data);
void drawVersusVerdict(void *data);
void updateOnlineVerdict(void *data);
void drawOnlineVerdict(void *data);
void initVersusResults(void *data);
void updateVersusResults(void *data);
void drawVersusResults(void *data);
void updateMissionIntro(void *data);
void drawMissionIntro(void *data);
void updateMissionVerdict(void *data);
void drawMissionVerdict(void *data);
void updateRoundIntro(void *data);
void drawRoundIntro(void *data);
void updateTimeUp(void *data);
void drawTimeUp(void *data);
void initOnlineResults(void *data);
void updateOnlineResults(void *data);
void drawOnlineResults(void *data);
void updateOnlineMissionVerdict(void *data);
void drawOnlineMissionVerdict(void *data);
