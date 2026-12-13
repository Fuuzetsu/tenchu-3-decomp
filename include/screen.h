#pragma once

#include "game_state.h"

struct GammaRamp {
    unsigned char red[256], green[256], blue[256];
};

enum GameFlag {
    PlayerOneConnected = 1,
    SplitScreen = 0x04000000,
    Timing50Hz = 0x08000000,
    GamePaused = 0x80000000
};

enum ScreenEffect {
    BlendPreviousFrame = 1,
    BlendModeMask = 7,
    InvertedRamp = 8,
    FogOverride = 0x20,
    FirstRamp = 0x100,
    SecondRamp = 0x200
};

extern unsigned screenEffects;
extern unsigned displayFlags;
extern unsigned frameBlend;
extern int requestedRamp;
extern int appliedRamp;
extern GammaRamp invertedRamp;
extern GammaRamp normalRamp;
extern "C" void __stdcall SetGammaRamp(unsigned flags, const GammaRamp *ramp);

void drawScreenQuad(int depth, unsigned color, int blend, int option);
void drawLetterbox();
void enableRamp(int player);
void disableRamp(int player);
void updateGamma();
void setFrameBlend(unsigned mode, int amount);
void drawFrameEffects();
void pulseIndicator(int x, int y, int style, int restart);
void fadeIndicator(int x, int y, int style);
void pulseMenuIndicator(int x, int y, int style, int restart);
extern int indicatorGrayscale;
