#include "skill_demo.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "view.h"

enum { PieceCount = 600, BatchSize = PieceCount / 4 };
struct SkillFragments : Task {
    SkillDisplay *display;
    Vec4 unknown24;
    Vec4 position[PieceCount], velocity[PieceCount];
    float angle[PieceCount], spin[PieceCount], radius[PieceCount];
    short tile[PieceCount];
    unsigned char alpha[PieceCount];
    short life[PieceCount], phase[PieceCount];
};

void updateSkillFragments(void *task);
void drawSkillFragments(void *task);
void submitSkillFragments(SkillFragments *strip);

Task *createSkillFragments(SkillDisplay *display)
{
    SkillFragments *strip = (SkillFragments *)createTask(updateSkillFragments, 23000, sizeof(SkillFragments), "SSDfr");
    int n;
    if (strip) {
        strip->alternate = updateSkillFragments;
        strip->group = 3;
        strip->display = display;
        for (n = 0; n < PieceCount; ++n) {
            strip->angle[n] = 0.0f;
            strip->phase[n] = 0;
        }
    }
    return strip;
}

void updateSkillFragments(void *task)
{
    SkillFragments *strip = (SkillFragments *)task;
    SkillDisplay *display = strip->display;
    int n;
    if ((stageSignals & EndStage) || display->frame <= 1) {
        destroyTask((Task *)task);
        return;
    }
    if (!display->reveal)
        return;
    for (n = 0; n < PieceCount; ++n) {
        switch (strip->phase[n]) {
        case 0:
            subtractVector(&strip->position[n], &primaryCamera->target, &primaryCamera->eye);
            normalizedVector(&strip->position[n], &strip->position[n]);
            scaleXYZ(&strip->position[n], &strip->position[n], 100.0f);
            addVector(&strip->position[n], &strip->position[n], &primaryCamera->eye);
            strip->position[n].x += (randomUnit() + -0.5f) * 120.0f;
            strip->position[n].y += randomUnit() * 10.0f + 35.0f;
            strip->velocity[n].x = (randomUnit() + -0.5f) * 0.2f;
            strip->velocity[n].y = (randomUnit() + -1.0f) * 2.0f;
            strip->velocity[n].z = (randomUnit() + -0.5f) * 0.2f;
            strip->velocity[n].w = 0.0f;
            if (!randomBelow(50))
                scaleXYZ(&strip->velocity[n], &strip->velocity[n], 3.0f);
            strip->angle[n] = (randomUnit() + -0.5f) * 6.28318531f;
            strip->spin[n] = (randomUnit() + -0.5f) * 0.05f;
            strip->life[n] = randomBelow(30);
            strip->radius[n] = randomUnit() * 5.0f + 20.0f;
            strip->tile[n] = randomBelow(4);
            if (n < PieceCount / 2)
                strip->alpha[n] = 120 - (30 - strip->life[n]) * 2;
            else
                strip->alpha[n] = 60 - (30 - strip->life[n]);
            ++strip->phase[n];
            break;
        case 1:
            strip->velocity[n].y -= 0.03f;
            strip->velocity[n].x += (randomUnit() + -0.5f) * 0.1f;
            strip->velocity[n].z += (randomUnit() + -0.5f) * 0.1f;
            addVector(&strip->position[n], &strip->position[n], &strip->velocity[n]);
            strip->angle[n] = wrapAngle(strip->angle[n] + strip->spin[n]);
            if (strip->life[n])
                --strip->life[n];
            strip->radius[n] -= 0.5f;
            if (!(strip->life[n] % 5))
                ++strip->tile[n];
            if (strip->tile[n] > 3)
                strip->tile[n] = 0;
            if (n < PieceCount / 2 && strip->alpha[n] >= 2)
                strip->alpha[n] -= 2;
            else if (strip->alpha[n] >= 1)
                strip->alpha[n] -= 1;
            if (display->frame < 15)
                strip->alpha[n] = display->frame * 30 / 15;
            if (!strip->life[n] && display->frame >= 15)
                strip->phase[n] = 0;
            break;
        }
    }
    drawSkillFragments(task);
}

void drawSkillFragments(void *task)
{
    SkillFragments *spray = (SkillFragments *)task;
    SkillDisplay *demo = spray->display;
    if (!demo->reveal)
        return;
    if (demo->frame > 15)
        drawScreenQuad(0, 0xff000000, 0, 0);
    if (demo->frame > 15)
        submitSkillFragments(spray);
}

void submitSkillFragments(SkillFragments *strip)
{
    ApiMatrix world;
    TexturedPoint v[4];
    int n;
    float cosRadius, sinRadius;
    apiIdentity(&world);
    v[0].v = v[1].v = 160.5f / 256.0f;
    v[2].v = v[3].v = 191.5f / 256.0f;

// Only the first and last quarters are submitted. Both batches report
// 150 quads even if the phase and life tests skipped some entries.
#define FRAGMENT_BATCH(first, last, blend, count)                                   \
    beginEffect(0);                                                                  \
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<blend>));                       \
    appendEffectFloat(0.0f);                                                         \
    appendEffectWord(6);                                                             \
    appendEffectWord(WorldTextureFormat);                                            \
    appendEffectWord(sizeof(TexturedPoint));                                         \
    appendEffectMatrix(&world);                                                      \
    for (n = first; n < last; ++n) {                                                 \
        if (!strip->phase[n])                                                        \
            continue;                                                               \
        if (!strip->life[n])                                                         \
            continue;                                                               \
        cosRadius = cosine(strip->angle[n]) * strip->radius[n];                       \
        sinRadius = sine(strip->angle[n]) * strip->radius[n];                          \
        v[0].x = strip->position[n].x - cosRadius;                                    \
        v[0].y = -strip->position[n].y - sinRadius;                                    \
        v[1].x = strip->position[n].x + sinRadius;                                     \
        v[1].y = -strip->position[n].y - cosRadius;                                   \
        v[2].x = strip->position[n].x - sinRadius;                                     \
        v[2].y = -strip->position[n].y + cosRadius;                                   \
        v[3].x = strip->position[n].x + cosRadius;                                    \
        v[3].y = -strip->position[n].y + sinRadius;                                    \
        v[0].z = v[1].z = v[2].z = v[3].z = strip->position[n].z;                     \
        v[0].u = v[2].u = (strip->tile[n] * 32.0f + 0.5f) / 256.0f;                   \
        v[1].u = v[3].u = v[0].u + 31.0f / 256.0f;                                    \
        v[0].color = v[1].color = v[2].color = v[3].color =                           \
            ((unsigned)(strip->alpha[n] / 3 * 2) << 24) | 0x73390b;                   \
        APPEND_WORLD_VERTEX(v[0]);                                                    \
        APPEND_WORLD_VERTEX(v[1]);                                                    \
        APPEND_WORLD_VERTEX(v[3]);                                                    \
        APPEND_WORLD_VERTEX(v[2]);                                                    \
    }                                                                                \
    appendEffectWord(count);                                                         \
    endEffect()

    FRAGMENT_BATCH(0, BatchSize, InverseSourceAlpha, n);
    FRAGMENT_BATCH(PieceCount - BatchSize, PieceCount, BlendOne, BatchSize);
#undef FRAGMENT_BATCH
}
