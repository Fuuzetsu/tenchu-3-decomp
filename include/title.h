#pragma once

#include "archive.h"
#include "mission.h"

struct TitleLayer : Task {
    TitleTask *menu;
    unsigned *choice;
    unsigned phase;
    float alpha, brightness, offset;
    short index, delay;
    signed char display, brightening;
    short unknown3e;
    SpritePacket sprites[2];
};

extern SceneFile titleFiles[6];
extern ArchiveEntry titlePages[6][7], extraTitlePages[7];
extern SpriteLayout japaneseTitleArt[33], localizedTitleArt[18];
extern int titleCursorX[2];
extern int titleLanguage;

void runJapaneseTitle(void *data);
void runLocalizedTitle(void *data);
void updateTitleBackground(void *data);
void drawTitleBackground(void *data);

// The title and results screens share these folded texture hooks.
void uploadResultPage(void *page, int mode);
void prepareResultQuad(TexturedPacket *packet, int vertices);

void updateTitleFlash(void *data);
void drawTitleFlash(void *data);
void updateTitleLettering(void *data);
void drawTitleLettering(void *data);
void updateTitleShadow(void *data);
void drawTitleShadow(void *data);
void updateStartPrompt(void *data);
void drawStartPrompt(void *data);
void updateTitleGlyph(void *data);
void drawTitleGlyph(void *data);
void drawJapaneseTitle(void *data);
void beginResultTextures();
struct OptionsTask;
struct TutorialMenu;
OptionsTask *openOptions(int *result);
TutorialMenu *openTutorialMenu(int *result);

template <class Menu>
struct MenuBackground : Task {
    Menu *menu;
    int *result;
    int phase;
    short scroll, unknown2e;
    SpritePacket sprites[4];
};
