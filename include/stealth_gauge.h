#pragma once

#include "stealth.h"
#include "results.h"

enum { MaxStealthGauge = 36, PointsPerSymbol = 4, LastSymbol = 8 };

struct GaugeGlyph {
    short x, y;
    unsigned char alpha, unknown05;
    short fade, spread;
};

struct GaugeBurst {
    float centerX, centerY, x, y, dx, dy;
    unsigned char alpha, unknown19;
    short fade;
};

struct GaugeAward : Task {
    short points, player, symbols, index;
    short interval, remaining, unknown2c, phase;
    GaugeGlyph glow, glyph, shadow;
    GaugeBurst burst;
};

struct GaugeChange : Task {
    short player, offset;
    unsigned char alpha, unknown25;
    short frames, phase;
};

struct SkillDemo : Task {
    Actor *actor;
    short player, remaining, phase;
};

extern short gaugeU[9], glyphV[9], glowV[9];

struct GaugeFragments;
void updateGaugeAward(void *task);
void drawGaugeAward(void *task);
void updateGaugeGlow(GaugeAward *award, GaugeGlyph *glow);
void drawGaugeGlow(GaugeAward *award, GaugeGlyph *glow);
void updateGaugeGlyph(GaugeAward *award, GaugeGlyph *glyph);
void drawGaugeGlyph(GaugeAward *award, GaugeGlyph *glyph);
void updateGaugeBurst(GaugeAward *award, GaugeBurst *burst);
void drawGaugeBurst(GaugeAward *award, GaugeBurst *burst);
void updateGaugeShadow(GaugeAward *award, GaugeGlyph *shadow);
void drawGaugeShadow(GaugeAward *award, GaugeGlyph *shadow);
GaugeChange *raiseGauge(short amount, short player);
void updateGaugeIncrease(void *task);
void drawGaugeIncrease(void *task);
GaugeChange *lowerGauge(short amount, short player);
void updateGaugeDecrease(void *task);
GaugeFragments *scatterGaugeSymbol(int index);
SkillDemo *startSkillDemo(short player);
void updateSkillDemo(void *task);

enum { FragmentCount = 30 };
struct GaugeFragments : Task {
    float originX, originY;
    float x[FragmentCount], y[FragmentCount];
    float dx[FragmentCount], dy[FragmentCount];
    float angle[FragmentCount], spin[FragmentCount], size[FragmentCount];
    unsigned char alpha[FragmentCount];
    short tile[FragmentCount], life[FragmentCount];
    short remaining, phase[FragmentCount];
};

void updateGaugeFragments(void *task);
void drawGaugeFragments(void *task);
void submitGaugeFragments(GaugeFragments *fragments);

struct StealthGauge : Task {
    short player, pulse;
};

int showStageOverlay();
StealthGauge *createStealthGauge(short player);
void updateStealthGauge(void *task);
void drawStealthGauge(void *task);
void drawGaugeFill(StealthGauge *display);
void drawGaugeBackground(StealthGauge *display);
