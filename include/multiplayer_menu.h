#pragma once

#include "dialog.h"
#include "title.h"

struct MenuSmoke;
struct PortraitFlame;
struct MultiplayerArt {
    void *pages[33];
    SpritePacket sprites[32];
};

struct MultiplayerMenu : Task {
    unsigned *result;
    int unknown24;
    PortraitFlame *flames[2];
    MenuSmoke *smoke;
    int phase;
    short cursor[2], previous[2];
    signed char confirmed[2];
    short timer, offset;
    unsigned char unknown46, versus;
    short timeChoice, unknown4a, lastTime, unknown4e;
    // The folded upload hook still reads a slot by Xbox texture ID.
    // Some IDs reach into the packet storage. The hook ignores that argument.
    union {
        MultiplayerArt art;
        void *legacySlots[256];
    };
};

struct MultiplayerBackdrop : Task {
    MultiplayerMenu *menu;
    unsigned *result;
    int unknown28[2];
    SpritePacket sprite;
};

struct FallingPanel : Task {
    MultiplayerMenu *menu;
    int phase, speed, delay;
    SpritePacket sprite;
};

struct RosterEntry {
    short character, delay, speed;
};

extern int padDialogOpen;
extern DialogBox padDialog;
extern SpritePacket *spriteBuffer;
extern SpriteLayout missingPadArt, multiplayerBackdrop;
extern SpriteLayout versusArt[32], versusAlternate, coopArt[15], coopAlternate;
extern signed char versusGrid[24];
extern RosterEntry versusRoster[20], coopRoster[3];
extern SpriteLayout multiplayerStageArt[22], timeArt[4], stagesHeader, stageSelectHeader;
extern SpriteLayout stageDescriptions[6];
extern signed char slideDirection[20];
extern short multiplayerStages[2][6];

MenuSmoke *startMenuSmoke(int depth);
void stopMenuSmoke(MenuSmoke *smoke);
MultiplayerMenu *openMultiplayerMenu(unsigned *result);
void loadMultiplayerMenu(void *data);
void selectVersusRoster(void *data);
void selectCoopRoster(void *data);
void selectMultiplayerStage(void *data);
void drawMultiplayerBackdrop(void *data);
void dropRosterPanel(void *data);

extern signed char sessionStageRanks[6];
extern short versusTimeChoice;

extern signed char sessionCharacterFlags;
extern unsigned sessionRosterMask;

// The selection flame is shared with the single-player character screen.
struct PortraitFlame : Task {
    Vec4 origin;
};
PortraitFlame *startPortraitFlame(const Vec4 *origin, float size, int count);
