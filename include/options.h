#pragma once

#include "title.h"

struct OptionMove {
    enum Kind { Still, ExpandX, ExpandY, Wipe, Slide, FadeIn, Stagger, Cursor, Slider, IfUnlocked };
    short type, delay;
};

struct OptionPage {
    TaskCallback run;
    SpriteLayout *art;
    OptionMove *outgoing, *incoming;
    int count, first, last;
    short duration, unused;
};

struct OptionPackets {
    void *pages[29];
    SpritePacket sprites[45], help[3];
};

struct OptionsTask : Task {
    TaskCallback next;
    SpriteLayout *layout;
    int *result;
    void *archive;
    unsigned previousButtons;
    int phase, count;
    short frames, slide, alpha;
    unsigned char ready;
    signed char cursor, row, column, page, unknown47;
    signed char difficulty, stealthKills, regionalEffects, unknown4b;
    signed char musicVolume, effectsVolume, soundMode, voice;
    signed char vibration[2], controlRow[2], controlMode[2];
    signed char binding[2], byAction[2][8];
    signed char autoSave, skillPhase, skillVisible, unknown6b;
    signed char manualCamera[2], scroll, scrollDelay;
    union {
        OptionPackets art;
        void *legacySlots[256];
    };
};

typedef MenuBackground<OptionsTask> OptionsBackground;

struct OptionSound : Task {
    int phase;
    unsigned short sound;
    short interval, frames;
    short unused2a[3];
};

extern SceneFile optionFiles[6];
extern ArchiveEntry optionPages[6][29];
extern SpriteLayout optionBackdrop[4];

void loadOptions(void *data);
void updateOptionsBackground(void *data);
void enterOptionPage(void *data);
void leaveOptionPage(void *data);
void startOptionSound(unsigned short sound, short interval);
void updateOptionSound(void *data);

extern SpriteLayout localizedOptionArt[51];
extern SpriteLayout japaneseOptionArt[45];
extern SpriteLayout rankArt[48];
extern SpriteLayout soundOptionArt[48];
extern SpriteLayout controlArt[40];
extern SpriteLayout saveOptionArt[21];
extern SpriteLayout savePromptArt[2], brightnessArt;
extern SpriteLayout skillListArt[39];
extern SpriteLayout skillPanelArt[2][30];
extern SpriteLayout skillPanelFrame;
extern OptionPage localizedOptionPages[12], japaneseOptionPages[12];
extern signed char rankMissionOrder[3][13];

void runLocalizedOptions(void *data);
void runJapaneseOptions(void *data);
void runMissionRanks(void *data);
void runSoundOptions(void *data);
void runControlOptions(void *data);
void runSaveOptions(void *data);
void runSkillList(void *data);
void runOptionTransfer(void *data);
void showBrightnessChart(void *data);
