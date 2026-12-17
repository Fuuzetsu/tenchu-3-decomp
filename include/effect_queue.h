#pragma once

#include "math_api.h"

// A command starts with its length in words, draw callback and depth.
// The callback determines the remaining layout, including vertex format.
union EffectWord {
    unsigned bits;
    float scalar;
};

typedef void (*EffectCallback)(int view, unsigned offset);
#define EFFECT_ADDRESS(callback) ((unsigned)(unsigned long)(EffectCallback)(callback))

enum { WordsPerView = 65536, CommandsPerView = 1024 };
extern EffectWord effectWords[2 * WordsPerView];
extern unsigned effectOffsets[2 * CommandsPerView];
extern unsigned effectWordCount[2], effectCount[2];
extern int readyEffects[2];

// Single-player commands can extend into the second viewport's storage.
#define EFFECT_WORDS(view) ((EffectWord *)((char *)effectWords + (view) * sizeof(EffectWord[WordsPerView])))
#define EFFECT_OFFSETS(view) ((unsigned *)((char *)effectOffsets + (view) * sizeof(unsigned[CommandsPerView])))

void resetEffectQueue();
void captureEffectCounts();
void beginEffect(int view);
void appendEffectWord(unsigned value);
void appendEffectFloat(float value);
void appendEffectMatrix(const Matrix4 *matrix);
void appendEffectPosition(float x, float y, float z);
void appendEffectUV(float u, float v);
void endEffect();
void drawEffects(int view);

extern ApiMatrix firstViewMatrix, secondViewMatrix;
extern ApiMatrix firstProjection, secondProjection;
extern ApiMatrix firstOrtho, secondOrtho;
void effectView(int view, Matrix4 *matrix);
void effectProjection(int view, Matrix4 *matrix);
void effectOrtho(int view, Matrix4 *matrix);
int rejectEffect(int view, ApiVector4 position);
