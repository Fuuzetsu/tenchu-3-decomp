#include "effect_queue.h"
#include "linkage.h"

DATA_SECTION EffectWord effectWords[2 * WordsPerView] = {};
DATA_SECTION unsigned effectOffsets[2 * CommandsPerView] = {};
DATA_SECTION unsigned effectWordCount[2] = {};
DATA_SECTION unsigned effectCount[2] = {};
DATA_SECTION int readyEffects[2] = {};
DATA_SECTION int effectViewport = 0;
DATA_SECTION unsigned effectStart = 0;
DATA_SECTION unsigned effectLength = 0;

void resetEffectQueue()
{
    effectWordCount[0] = 0;
    effectWordCount[1] = 0;
    effectCount[0] = 0;
    effectCount[1] = 0;
}

void captureEffectCounts()
{
    readyEffects[0] = effectCount[0];
    readyEffects[1] = effectCount[1];
}

void beginEffect(int view)
{
    effectViewport = view;
    EFFECT_OFFSETS(effectViewport)[effectCount[effectViewport]] = effectWordCount[effectViewport];
    ++effectCount[effectViewport];
    effectStart = effectWordCount[effectViewport];
    ++effectWordCount[effectViewport];
    effectLength = 1;
}

void appendEffectWord(unsigned value)
{
    EFFECT_WORDS(effectViewport)[effectWordCount[effectViewport]].bits = value;
    ++effectWordCount[effectViewport];
    ++effectLength;
}

void appendEffectFloat(float value)
{
    EFFECT_WORDS(effectViewport)[effectWordCount[effectViewport]].scalar = value;
    ++effectWordCount[effectViewport];
    ++effectLength;
}

void appendEffectMatrix(const Matrix4 *matrix)
{
#define APPEND_ROW(row)                           \
    appendEffectFloat(matrix->rows[row].x);       \
    appendEffectFloat(matrix->rows[row].y);       \
    appendEffectFloat(matrix->rows[row].z);       \
    appendEffectFloat(matrix->rows[row].w)
    APPEND_ROW(0);
    APPEND_ROW(1);
    APPEND_ROW(2);
    APPEND_ROW(3);
#undef APPEND_ROW
}

void appendEffectPosition(float x, float y, float z)
{
    appendEffectFloat(x);
    appendEffectFloat(y);
    appendEffectFloat(z);
}

void endEffect()
{
    EFFECT_WORDS(effectViewport)[effectStart].bits = effectLength;
}

void appendEffectUV(float u, float v)
{
    appendEffectFloat(u);
    appendEffectFloat(v);
}
