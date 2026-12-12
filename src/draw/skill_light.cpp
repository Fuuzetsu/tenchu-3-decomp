#include "skill_demo.h"
#include "draw_queue.h"
#include "effect_render.h"
#include "effect_vertices.h"

struct SkillLight : Task {
    SkillDisplay *display;
    float size;
    unsigned char alpha, unknown29;
    short symbol, frames, phase;
};

void updateSkillLight(void *task);
void drawSkillLight(void *task);
void submitSkillLight(SkillLight *light, int foreground);

Task *createSkillLight(SkillDisplay *display)
{
    SkillLight *light = (SkillLight *)createTask(updateSkillLight, 23000, sizeof(SkillLight), "SSDlm");
    if (light) {
        light->alternate = drawSkillLight;
        light->group = 3;
        light->display = display;
        light->phase = 0;
    }
    return light;
}

void updateSkillLight(void *task)
{
    SkillLight *glow = (SkillLight *)task;
    SkillDisplay *show = glow->display;
    short interval = demoFlashPeriod[DEMO_RATE];
    if ((stageSignals & EndStage) || show->reveal) {
        destroyTask((Task *)task);
        return;
    }
    switch (glow->phase) {
    case 0:
        glow->symbol = 0;
        if (show->frame <= demoDuration[DEMO_RATE] - demoVoiceDelay[DEMO_RATE]) {
            glow->size = 300.0f;
            glow->alpha = 20;
            glow->frames = demoFlashTime[DEMO_RATE];
            ++glow->phase;
        }
        break;
    case 1:
        if (glow->frames > 3)
            --glow->frames;
        else
            ++glow->phase;
        if (!(glow->frames % interval)) {
            glow->size = 300.0f;
            glow->alpha = 20;
            ++glow->symbol;
        }
        if (glow->frames % interval > interval * 3 / 4)
            glow->size -= 40.0f;
        else if (glow->frames % interval <= interval / 2)
            glow->size += 5.0f;
        if (glow->frames % interval > interval * 3 / 4)
            glow->alpha += 20;
        else if (glow->frames % interval <= interval / 2 && glow->alpha >= 10)
            glow->alpha -= 10;
        break;
    }
    drawSkillLight(task);
}

void drawSkillLight(void *task)
{
    SkillLight *glow = (SkillLight *)task;
    SkillDisplay *show = glow->display;
    if (!glow->phase)
        return;
    if (show->frame >= demoDuration[DEMO_RATE] - demoVoiceDelay[DEMO_RATE])
        return;
    if (show->frame < demoDuration[DEMO_RATE] - demoVoiceDelay[DEMO_RATE] - demoFlashTime[DEMO_RATE])
        return;
    submitSkillLight(glow, 0);
    submitSkillLight(glow, 1);
}

void submitSkillLight(SkillLight *light, int foreground)
{
    ApiMatrix world;
    float center, halfHeight;
    TextureVertex v[4];
    apiIdentity(&world);
    center = 240.0f;
    halfHeight = light->size;
    v[0].x = 320.0f - light->size;
    v[0].y = center - 20.0f - halfHeight;
    v[1].x = 320.0f + light->size;
    v[1].y = center - 20.0f - halfHeight;
    v[2].x = 320.0f - light->size;
    v[2].y = center - 20.0f + halfHeight;
    v[3].x = 320.0f + light->size;
    v[3].y = center - 20.0f + halfHeight;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
    v[0].u = v[2].u = gaugeU[light->symbol] / 4096.0f;
    v[1].u = v[3].u = (gaugeU[light->symbol] + 1008) / 4096.0f;
    if (light->frames >= demoFlashPeriod[DEMO_RATE] / 2 && foreground) {
        v[0].v = v[1].v = glyphV[light->symbol] / 4096.0f;
        v[2].v = v[3].v = (glyphV[light->symbol] + 1008) / 4096.0f;
    } else {
        v[0].v = v[1].v = glowV[light->symbol] / 4096.0f;
        v[2].v = v[3].v = (glowV[light->symbol] + 1008) / 4096.0f;
    }
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
    if (foreground)
        v[0].color = ((unsigned)light->alpha << 24) | 0x648a44;
    else
        v[0].color = ((unsigned)light->alpha << 24) | 0x802020;
    v[1].color = v[2].color = v[3].color = v[0].color;
    beginEffect(0);
    if (foreground)
        appendEffectWord(EFFECT_ADDRESS(drawOrthoTexture<BlendOne>));
    else
        appendEffectWord(EFFECT_ADDRESS(drawOrthoTexture<InverseSourceAlpha>));
    appendEffectFloat(0.0f);
    if (light->symbol < LastSymbol)
        appendEffectWord(9);
    else
        appendEffectWord(2);
    appendEffectWord(TextureFormat);
    appendEffectWord(sizeof(TextureVertex));
    appendEffectMatrix(&world);
    APPEND_QUAD(v, APPEND_SCREEN_VERTEX);
    endEffect();
}
