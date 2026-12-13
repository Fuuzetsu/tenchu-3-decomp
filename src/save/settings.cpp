#include "settings.h"
#include "save.h"
#include "audio.h"
#include "linkage.h"

struct LanguagePair {
    signed char text, voice;
};

DATA_SECTION LanguagePair defaultLanguages[] = {
    {0, 0}, {1, 1}, {2, 0}, {3, 1}, {4, 1}, {5, 5}, {1, 1}, {1, 1},
};

DATA_SECTION unsigned short releaseLanguage = 0;
DATA_SECTION unsigned short gameLanguage = 0;
DATA_SECTION unsigned short defaultVoice = 0;
DATA_SECTION unsigned short textLanguage = 0;
DATA_SECTION unsigned short voiceLanguage = 0;
DATA_SECTION unsigned short regionalEffectMode = 0;

extern "C" unsigned __stdcall XGetLanguage();
enum { ConsoleEnglish = 1, ConsoleJapanese = 2 };

// The option stored in the save is relative to the release language.
#define APPLY_VOICE_OPTION()                                                           \
    switch (gameSave.data.voiceOption) {                                               \
    case 0:                                                                            \
        textLanguage = defaultLanguages[releaseLanguage].text;                         \
        voiceLanguage = defaultLanguages[releaseLanguage].voice;                       \
        break;                                                                         \
    case 1:                                                                            \
        textLanguage = defaultLanguages[releaseLanguage].text;                         \
        voiceLanguage = (releaseLanguage != Japanese && releaseLanguage != French)     \
                      ? Japanese : English;                                            \
        break;                                                                         \
    case 2:                                                                            \
        textLanguage = 6;                                                              \
        voiceLanguage = 6;                                                             \
        break;                                                                         \
    }

void applySettings()
{
    unsigned short volume;
    applyRegionalEffects();
    volume = volumeSetting(gameSave.data.musicVolume);
    limitMusicVolume(volume, volume);
    volume = volumeSetting(gameSave.data.effectsVolume);
    setEffectsVolume(volume, volume);
    APPLY_VOICE_OPTION()
}

void applyRegionalEffects()
{
    if (releaseLanguage == Japanese) {
        if (gameSave.data.settings[3])
            regionalEffectMode = 0;
        else
            regionalEffectMode = 4;
    } else {
        if (releaseLanguage == 7)
            regionalEffectMode = 4;
        else
            regionalEffectMode = 0;
    }
}

void initLanguages()
{
    releaseLanguage = English;
    if (releaseLanguage == Japanese) {
        gameLanguage = Japanese;
        defaultVoice = Japanese;
        textLanguage = Japanese;
        voiceLanguage = Japanese;
    } else if (releaseLanguage == French) {
        gameLanguage = French;
        defaultVoice = Japanese;
        textLanguage = French;
        voiceLanguage = Japanese;
    } else {
        gameLanguage = English;
        defaultVoice = English;
        textLanguage = English;
        voiceLanguage = English;
    }

    if (releaseLanguage == Japanese || releaseLanguage == French) {
        if (XGetLanguage() == ConsoleEnglish)
            gameSave.data.voiceOption = 1;
        else if (XGetLanguage() == ConsoleJapanese)
            gameSave.data.voiceOption = 0;
        else
            gameSave.data.voiceOption = 0;
    } else {
        if (XGetLanguage() == ConsoleEnglish)
            gameSave.data.voiceOption = 0;
        else if (XGetLanguage() == ConsoleJapanese)
            gameSave.data.voiceOption = 1;
        else
            gameSave.data.voiceOption = 0;
    }
    APPLY_VOICE_OPTION()
}

// The localized branches at 0x273453 and 0x2ca500 use the same grouping.
int useDefaultRegionLayout()
{
    switch (releaseLanguage) {
    case French:
    case German:
    case Spanish:
    case Italian:
    case 6:
        return 0;
    default:
        return 1;
    }
}
