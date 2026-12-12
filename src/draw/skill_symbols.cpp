#include "skill_demo.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "linkage.h"

enum { DemoSymbols = 9 };

struct SkillSymbols : Task {
    SkillDisplay *display;
    Vec4 previous[DemoSymbols][4];
    float y[DemoSymbols], radius, scale[DemoSymbols];
    unsigned char alpha[DemoSymbols];
    float rise[DemoSymbols], angle[DemoSymbols], spin[DemoSymbols];
    short phase;
};

DATA_SECTION float symbolU[DemoSymbols] = {0, 0.25f, 0.5f, 0.75f, 0, 0.25f, 0.5f, 0.75f, 0.75f};
DATA_SECTION float symbolV[DemoSymbols] = {0, 0, 0, 0, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f};

void updateSkillSymbols(void *task);
void drawSkillSymbols(void *task);
void submitSkillSymbol(SkillSymbols *wheel, int index);
void submitSymbolTrail(SkillSymbols *wheel, int index);

Task *createSkillSymbols(SkillDisplay *display)
{
    SkillSymbols *wheel = (SkillSymbols *)createTask(updateSkillSymbols, 23000, sizeof(SkillSymbols), "SSDmj");
    int n;
    if (wheel) {
        wheel->alternate = drawSkillSymbols;
        wheel->group = 3;
        for (n = 0; n < DemoSymbols; ++n)
            wheel->angle[n] = 0.0f;
        wheel->display = display;
        wheel->phase = 0;
    }
    return wheel;
}

void updateSkillSymbols(void *task)
{
    SkillSymbols *wheel = (SkillSymbols *)task;
    SkillDisplay *show = wheel->display;
    int n, cornerIndex;
    short cutoff;
    if ((stageSignals & EndStage) || show->reveal) {
        destroyTask((Task *)task);
        return;
    }
    switch (wheel->phase) {
    case 0:
        for (n = 0; n < DemoSymbols; ++n) {
            cutoff = demoVoiceDelay[DEMO_RATE] + demoFlashPeriod[DEMO_RATE] * n;
            wheel->angle[n] = (randomUnit() + -0.5f) * 6.28318531f;
            wheel->y[n] = (randomUnit() + -0.5f) * 50.0f;
            // Alternate direction and bring each glyph to -15 degrees on cue.
            if (n % 2)
                wheel->spin[n] = (-0.26179939f - ((randomBelow(n / 3) + 1) * 6.28318531f + wheel->angle[n])) / cutoff;
            else
                wheel->spin[n] = (-0.26179939f - (wheel->angle[n] - (randomBelow(n / 3) + 1) * 6.28318531f)) / cutoff;
            wheel->rise[n] = (-150.0f - wheel->y[n]) / cutoff;
            for (cornerIndex = 0; cornerIndex < 4; ++cornerIndex)
                zeroVector(&wheel->previous[n][cornerIndex]);
            wheel->scale[n] = randomUnit() * 0.5f;
            wheel->alpha[n] = 100;
        }
        wheel->radius = 30.0f;
        ++wheel->phase;
        break;
    case 1:
        for (n = 0; n < DemoSymbols; ++n) {
            cutoff = demoDuration[DEMO_RATE] - demoVoiceDelay[DEMO_RATE] - demoFlashPeriod[DEMO_RATE] * n;
            if (show->frame >= cutoff || show->frame < cutoff - demoFlashPeriod[DEMO_RATE]) {
                wheel->angle[n] = wrapAngle(wheel->angle[n] + wheel->spin[n]);
                wheel->y[n] += wheel->rise[n];
                if (wheel->y[n] < -200.0f) {
                    wheel->spin[n] *= 0.99f;
                    wheel->rise[n] *= 0.97f;
                    if (wheel->alpha[n])
                        --wheel->alpha[n];
                }
            }
            if (show->frame < 70 && wheel->alpha[n] >= 5)
                wheel->alpha[n] -= 5;
        }
        if (show->frame >= demoDuration[DEMO_RATE] - 14)
            wheel->radius += 5.0f;
        break;
    }
    drawSkillSymbols(task);
}

void drawSkillSymbols(void *task)
{
    SkillSymbols *wheel = (SkillSymbols *)task;
    int n;
    if (!wheel->phase)
        return;
    for (n = 0; n < DemoSymbols; ++n)
        submitSymbolTrail(wheel, n);
    for (n = 0; n < DemoSymbols; ++n)
        submitSkillSymbol(wheel, n);
}

// The two passes use different texture coordinates but share a command layout.
#define DRAW_SYMBOL(vertices)                                            \
    beginEffect(0);                                                      \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));          \
    appendEffectFloat(center.z);                                         \
    if (index == LastSymbol)                                             \
        appendEffectWord(2);                                             \
    else                                                                 \
        appendEffectWord(9);                                             \
    appendEffectWord(WorldTextureFormat);                                 \
    appendEffectWord(sizeof(TexturedPoint));                              \
    appendEffectMatrix(&world);                                          \
    APPEND_QUAD(vertices, APPEND_WORLD_VERTEX);                           \
    endEffect()

void submitSkillSymbol(SkillSymbols *wheel, int index)
{
    SkillDisplay *show = wheel->display;
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    struct {
        TexturedPoint v[4];
        float bottomRadius, topRadius, bottom, top;
        float rightCos, rightSin, leftCos, leftSin;
    } glyph;
    int i;
    effectView(0, &view);
    apiIdentity(&world);
    world.rows[3].x = show->position.x;
    world.rows[3].y = -show->position.y;
    world.rows[3].z = show->position.z;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);

    glyph.leftSin = sine(wheel->angle[index]);
    glyph.leftCos = cosine(wheel->angle[index]);
    glyph.rightSin = sine(wrapAngle(wheel->angle[index] + 0.52359878f));
    glyph.rightCos = cosine(wrapAngle(wheel->angle[index] + 0.52359878f));
    glyph.top = wheel->y[index];
    glyph.bottom = wheel->y[index] + 50.0f;
    if (glyph.top < 0.0f)
        glyph.topRadius = squareRoot(-glyph.top) * 4.0f * wheel->scale[index] + wheel->radius;
    else
        glyph.topRadius = wheel->radius - 5.0f;
    if (glyph.bottom < 0.0f)
        glyph.bottomRadius = squareRoot(-glyph.bottom) * 4.0f * wheel->scale[index] + wheel->radius;
    else
        glyph.bottomRadius = wheel->radius - 5.0f;

    glyph.v[0].x = glyph.leftSin * glyph.topRadius;
    glyph.v[0].y = -glyph.top;
    glyph.v[0].z = glyph.leftCos * glyph.topRadius;
    glyph.v[1].x = glyph.rightSin * glyph.topRadius;
    glyph.v[1].y = -glyph.top;
    glyph.v[1].z = glyph.rightCos * glyph.topRadius;
    glyph.v[2].x = glyph.leftSin * glyph.bottomRadius;
    glyph.v[2].y = -glyph.bottom;
    glyph.v[2].z = glyph.leftCos * glyph.bottomRadius;
    glyph.v[3].x = glyph.rightSin * glyph.bottomRadius;
    glyph.v[3].y = -glyph.bottom;
    glyph.v[3].z = glyph.rightCos * glyph.bottomRadius;
    for (i = 0; i < 4; ++i) {
        wheel->previous[index][i].x = glyph.v[i].x;
        wheel->previous[index][i].y = glyph.v[i].y;
        wheel->previous[index][i].z = glyph.v[i].z;
        wheel->previous[index][i].w = 1.0f;
    }
    glyph.v[0].u = symbolU[index] + 0.25f;
    glyph.v[0].v = symbolV[index];
    glyph.v[1].u = symbolU[index];
    glyph.v[1].v = symbolV[index];
    glyph.v[2].u = symbolU[index] + 0.25f;
    glyph.v[2].v = symbolV[index] + 0.25f;
    glyph.v[3].u = symbolU[index];
    glyph.v[3].v = symbolV[index] + 0.25f;
    if (glyph.v[1].x > glyph.v[0].x)
        glyph.v[0].color = ((unsigned)(wheel->alpha[index] / 4) << 24) | 0x404048;
    else
        glyph.v[0].color = ((unsigned)(wheel->alpha[index] / 2) << 24) | 0x808090;
    glyph.v[1].color = glyph.v[2].color = glyph.v[3].color = glyph.v[0].color;
    DRAW_SYMBOL(glyph.v);
}

void submitSymbolTrail(SkillSymbols *wheel, int index)
{
    SkillDisplay *show = wheel->display;
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    int i;
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    world.rows[3].x = show->position.x;
    world.rows[3].y = -show->position.y;
    world.rows[3].z = show->position.z;
    for (i = 0; i < 4; ++i) {
        v[i].x = wheel->previous[index][i].x;
        v[i].y = wheel->previous[index][i].y;
        v[i].z = wheel->previous[index][i].z;
        center.x += v[i].x;
        center.y += v[i].y;
        center.z += v[i].z;
    }
    center /= 4.0f;
    center.w = 1.0f;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);

    v[0].u = v[2].u = (gaugeU[index] + 1008) / 4096.0f;
    v[1].u = v[3].u = gaugeU[index] / 4096.0f;
    v[0].v = v[1].v = glyphV[index] / 4096.0f;
    v[2].v = v[3].v = (glyphV[index] + 1008) / 4096.0f;
    v[0].color = v[1].color = v[2].color = v[3].color =
        ((unsigned)(wheel->alpha[index] / 6) << 24) | 0x808090;
    DRAW_SYMBOL(v);
}
