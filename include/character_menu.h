#pragma once

#include "archive.h"
#include "lighting.h"
#include "sprite.h"
#include "wind.h"

struct CharacterFigure;
struct SelectionShadow;
struct SelectionScenery;
struct SelectionWave;
struct PortraitFlame;

enum SelectionSignal {
    BeginEntrance = 1,
    EntranceComplete = 2,
    EnableSelection = 4,
    ConfirmationComplete = 8
};

enum SelectionVisibility { ShowNames = 0x4000, ShowShadow = 0x8000 };

struct CharacterMenu : Task {
    short phase, timer;
    int result;
    unsigned *choice;
    unsigned char *archive;
    unsigned char loaded;
    signed char closing, layout, unknown33;
    short cursor, previous;
    unsigned signals, visible, color;
    unsigned char *motion;
    unsigned long background;
    unsigned char *textures;
    unsigned long equipment;
    unsigned char *unknown54;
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
SelectionWave *startSelectionWave(CharacterMenu *menu, int index, int parameter);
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

enum SelectionPiece { LeftPaper, RightPaper, LeftScreen, RightScreen, ScreenFrame, TesshuShadow };

struct SelectionScenery : Task {
    short phase, piece;
    CharacterMenu *menu;
    unsigned long geometry;
    unsigned char *textures;
    ModelLighting model;
};

void updateSelectionScenery(void *data);
void redrawSelectionScenery(void *data);
void releaseSelectionScenery(void *data);

struct SelectionWave : Task {
    short phase, unknown22;
    CharacterMenu *menu;
    float x, y;
    void *buffers[5];
    unsigned unknown44;
    float scale, stepX, stepY;
    int unknown54, index, parameter;
    unsigned unknown60[4];
    int columns, rows, verticesX, verticesY;
};

extern unsigned selectionWaveColor;
void releaseSelectionWave(void *data);

struct ShadowSize {
    int center, bottom, width, height;
    unsigned tint;
    float scale, target;
};

struct SelectionShadow : Task {
    int phase;
    CharacterMenu *menu;
    int index, frame;
    SpritePacket sprites[4];
    ShadowSize sizes[4];
};

void drawSelectionShadow(void *data);
void initSelectionShadow(SelectionShadow *task, int side);

enum SelectionPose { RestPose, FocusPose, GainFocus, LoseFocus, ConfirmPose };

struct SelectionMotion {
    int track;
    signed char loop, next, blend, unused;
};

struct CharacterFigure : Task {
    int phase, character;
    CharacterMenu *menu;
    unsigned char unknown2c[16];
    int modelId;
    unsigned char unknown40[0xa0];
    ModelLighting model;
    int unknown278;
    unsigned char *motion;
    int unknown280, blendFrames;
    unsigned flags;
    int unknown28c;
    float unknown290, unknown294;
    int unknown298, unknown29c, unknown2a0, unknown2a4;
    SelectionMotion *poses;
    int requested, playing, showEquipment;
    float step;
};

struct SelectionEquipment : Task {
    int phase, preset;
    CharacterMenu *menu;
    CharacterFigure *figure;
    int joint;
    ModelLighting *parent;
    ModelLighting model;
};

extern short selectionModels[3], selectionEquipment[3];
extern SelectionMotion *selectionMotions[4];

void loadCharacterFigure(void *data);
void updateCharacterFigure(void *data);
void redrawCharacterFigure(void *data);
void releaseCharacterFigure(void *data);
SelectionEquipment *startSelectionEquipment(CharacterMenu *menu, CharacterFigure *figure, int side);
void updateSelectionEquipment(void *data);
void releaseSelectionEquipment(void *data);
