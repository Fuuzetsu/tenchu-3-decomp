#pragma once

#include "title.h"

struct TutorialPackets {
    void *pages[32];
    SpritePacket categories[9], lessons[9];
    SpritePacket frame[6], caption, diagram, viewport;
    unsigned char unused788[0x102c];
};

struct TutorialMenu : Task {
    unsigned unknown20;
    int *result;
    unsigned unknown28;
    void *archive;
    int phase, unknown34;
    short unknown38;
    unsigned char ready;
    signed char focus, category, lesson, unknown3e;
    unsigned unknown40, unknown44;
    // The old upload hook still indexes into task memory by Xbox texture ID.
    // Its argument is ignored. The visible sprites use the texture cache.
    union {
        TutorialPackets art;
        void *legacySlots[256];
    };
};

struct TutorialBackground : Task {
    TutorialMenu *menu;
    int *result;
    int phase;
    short scroll, unknown2e;
    SpritePacket sprites[4];
};

struct TutorialClip {
    unsigned offset, size;
};

extern SceneFile tutorialFiles[6];
extern ArchiveEntry tutorialPages[6][32];
extern SpriteLayout tutorialBackdrop[4], tutorialCategories[9], tutorialLessons[4][9];
extern SpriteLayout tutorialFrame[6], tutorialCaptions[3][9], tutorialDiagram, tutorialViewport;
extern TutorialClip localizedClips[3][9], japaneseClips[3][9];
extern int tutorialDiagrams[3][9];
extern signed char lessonCounts[4];

void loadTutorial(void *data);
void runTutorial(void *data);
void showTutorialClip(void *data);
void updateTutorialBackground(void *data);
