#pragma once

#include "archive.h"
#include "lighting.h"
#include "sprite.h"
#include "wind.h"

struct CharacterFigure;
struct SelectionShadow;
struct SelectionScenery;
struct SelectionEffect;
struct PortraitFlame;

struct CharacterMenu : Task {
    short phase, timer;
    int result;
    unsigned *choice;
    unsigned char *archive;
    unsigned char loaded;
    signed char closing, layout, unknown33;
    short cursor, previous;
    unsigned signals, visible, color;
    unsigned char *motion, *background, *textures, *equipment, *unknown54;
    CharacterFigure *figures[3];
    Wind *wind;
    PortraitFlame *flame, *haze;
    float lightScale;
    short lightSets[6][8], pose[4];
    int slots[5];
};

struct SelectionCamera : Task {
    Vec4 eye, target;
    int phase;
};

struct SelectionLabels : Task {
    int phase;
    CharacterMenu *menu;
    int layout;
    short alpha, unknown2e;
    SpritePacket sprites[8];
};

struct SelectionLights : Task {
    int phase;
    CharacterMenu *menu;
    unsigned mask, mode;
    Light snapshot[17];
    float fastAngle, fastRate, fastAmount, fastBase;
    float slowAngle, slowRate, slowAmount, slowBase;
    float scale;
};

extern SceneFile selectionFiles[6];
extern ArchiveEntry selectionPages[6][8];
extern SpriteTile selectionTiles[7], japaneseNames[3];
extern unsigned nameColors[7], selectedColors[7];
extern SpriteRegion selectionHeading, selectionGlow;
extern SpritePlacement headingBounds, glowBounds;
extern Vec4 headingAnchor;

CharacterMenu *openCharacterSelection(unsigned *choice, int mode);
void loadCharacterMenu(void *data);
void updateCharacterMenu(void *data);
void applySelectionCamera(void *data);
void drawSelectionLabels(void *data);
void updateSelectionLights(void *data);
SelectionScenery *startSelectionScenery(CharacterMenu *menu, int index);
SelectionEffect *startSelectionEffect(CharacterMenu *menu, int index, int duration);
SelectionShadow *startSelectionShadow(CharacterMenu *menu, int index);
CharacterFigure *startCharacterFigure(CharacterMenu *menu, int index);

struct SelectionSound : Task {
    int channel;
    unsigned delay, start;
    int sound;
};

typedef short SelectionLightSet[8];
extern SelectionLightSet *portraitLights[3];
extern short selectionOrder[3];

SelectionSound *delaySelectionSound(CharacterMenu *menu, int sound, int channel, unsigned delay);
void playSelectionSound(void *data);
