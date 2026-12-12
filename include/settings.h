#pragma once

enum Language { Japanese, English, French, German, Spanish, Italian };

extern unsigned short releaseLanguage, gameLanguage, defaultVoice;
extern unsigned short textLanguage, voiceLanguage, regionalEffectMode;

void applySettings();
void applyRegionalEffects();
void initLanguages();
int useDefaultRegionLayout();
