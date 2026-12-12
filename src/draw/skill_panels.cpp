#include "skill_demo.h"
#include "effect_render.h"
#include "effect_vertices.h"

enum { InnerPanels = 20, OuterPanels = 44, PanelCount = InnerPanels + OuterPanels };

struct SkillPanels : Task {
    SkillDisplay *display;
    float top[PanelCount], radius, scale[PanelCount];
    unsigned char alpha[PanelCount];
    float rise[PanelCount], angle[PanelCount], spin[PanelCount];
    short phase[PanelCount];
};

void updateSkillPanels(void *task);
void drawSkillPanels(void *task);
void submitSkillPanel(SkillPanels *strip, int index);

Task *createSkillPanels(SkillDisplay *display)
{
    SkillPanels *strip = (SkillPanels *)createTask(updateSkillPanels, 23000, sizeof(SkillPanels), "SSDpl");
    int n;
    if (strip) {
        strip->alternate = drawSkillPanels;
        strip->group = 3;
        strip->display = display;
        strip->radius = 40.0f;
        for (n = 0; n < PanelCount; ++n) {
            strip->angle[n] = 0.0f;
            strip->phase[n] = 0;
        }
    }
    return strip;
}

void updateSkillPanels(void *task)
{
    SkillPanels *strip = (SkillPanels *)task;
    SkillDisplay *display = strip->display;
    int n;
    if ((stageSignals & EndStage) || display->reveal) {
        destroyTask((Task *)task);
        return;
    }
    for (n = 0; n < PanelCount; ++n) {
        switch (strip->phase[n]) {
        case 0:
            if (n < InnerPanels)
                strip->angle[n] = wrapAngle(n * 6.28318531f / InnerPanels);
            else
                strip->angle[n] = wrapAngle((n - InnerPanels) * 6.28318531f / OuterPanels);
            strip->top[n] = 0.0f;
            if (n % 2)
                strip->spin[n] = 0.02617994f;
            else
                strip->spin[n] = -0.02617994f;
            strip->rise[n] = -20.0f;
            strip->scale[n] = randomUnit() * 0.5f + 0.2f;
            strip->alpha[n] = 40;
            ++strip->phase[n];
            break;
        case 1:
            strip->angle[n] = wrapAngle(strip->angle[n] + strip->spin[n]);
            strip->top[n] += strip->rise[n];
            if (display->frame < 70 && strip->alpha[n] >= 2)
                strip->alpha[n] -= 2;
            if (strip->top[n] < -250.0f)
                strip->rise[n] = 0.0f;
            break;
        }
    }
    if (display->frame >= demoDuration[DEMO_RATE] - 14)
        strip->radius += 5.0f;
    drawSkillPanels(task);
}

void drawSkillPanels(void *task)
{
    SkillPanels *strip = (SkillPanels *)task;
    int n;
    for (n = 0; n < InnerPanels; n += 2) {
        if (strip->phase[n])
            submitSkillPanel(strip, n);
    }
    // The outer loop stops at index 44 even though all 64 entries update.
    for (n = InnerPanels; n < OuterPanels; n += 2) {
        if (strip->phase[n])
            submitSkillPanel(strip, n);
    }
}

void submitSkillPanel(SkillPanels *strip, int index)
{
    SkillDisplay *show = strip->display;
    ApiMatrix view, world;
    ApiVector4 point(0, 0, 0, 1);
    struct {
        int outside[4];
        ScreenPoint v[4];
        float bottomRadius, topRadius, bottom, top;
        float rightCos, rightSin, leftCos, leftSin;
    } panel;
    effectView(0, &view);
    apiIdentity(&world);
    world.rows[3].x = show->position.x;
    world.rows[3].y = -show->position.y;
    world.rows[3].z = show->position.z;
    panel.leftSin = sine(strip->angle[index]);
    panel.leftCos = cosine(strip->angle[index]);
    panel.rightSin = sine(wrapAngle(strip->angle[index] + 0.78539816f));
    panel.rightCos = cosine(wrapAngle(strip->angle[index] + 0.78539816f));
    panel.top = strip->top[index];
    panel.bottom = 40.0f;

    if (index < InnerPanels) {
        if (panel.top < 0)
            panel.topRadius = squareRoot(-panel.top) * 3.0f * strip->scale[index] + strip->radius * 0.4f;
        else
            panel.topRadius = strip->radius * 0.4f - 5.0f;
        if (panel.bottom < 0)
            panel.bottomRadius = squareRoot(-panel.bottom) * 3.0f * strip->scale[index] + strip->radius * 0.4f;
        else
            panel.bottomRadius = strip->radius * 0.4f - 5.0f;
    } else {
        if (panel.top < 0)
            panel.topRadius = squareRoot(-panel.top) * 10.0f * strip->scale[index] + strip->radius;
        else
            panel.topRadius = strip->radius - 5.0f;
        if (panel.bottom < 0)
            panel.bottomRadius = squareRoot(-panel.bottom) * 10.0f * strip->scale[index] + strip->radius;
        else
            panel.bottomRadius = strip->radius - 5.0f;
    }

#define PANEL_CORNER(i, sinValue, cosValue, height, radial)      \
    panel.v[i].x = panel.sinValue * panel.radial;                 \
    panel.v[i].y = -panel.height;                                 \
    panel.v[i].z = panel.cosValue * panel.radial;                 \
    point.x = panel.v[i].x;                                      \
    point.y = panel.v[i].y;                                      \
    point.z = panel.v[i].z;                                      \
    point.w = 1.0f;                                              \
    apiTransform4(&point, &point, &world);                         \
    apiTransform4(&point, &point, &view);                          \
    panel.outside[i] = rejectEffect(0, point)
    PANEL_CORNER(0, leftSin, leftCos, top, topRadius);
    PANEL_CORNER(1, rightSin, rightCos, top, topRadius);
    PANEL_CORNER(2, leftSin, leftCos, bottom, bottomRadius);
    PANEL_CORNER(3, rightSin, rightCos, bottom, bottomRadius);
#undef PANEL_CORNER

    if (!panel.outside[0] || !panel.outside[1] || !panel.outside[2] || !panel.outside[3]) {
        if (index < InnerPanels) {
            panel.v[0].color = panel.v[1].color = 0x24190e;
            panel.v[2].color = panel.v[3].color = ((unsigned)(strip->alpha[index] * 2) << 24) | 0x968a58;
        } else {
            panel.v[0].color = panel.v[1].color = 0x19140e;
            panel.v[2].color = panel.v[3].color = ((unsigned)(strip->alpha[index] * 2) << 24) | 0x19140e;
        }
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS((drawSolidFace<TriangleStrip, BlendOne>)));
        appendEffectFloat(point.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&world);
#define APPEND_COLOR(p)                             \
        appendEffectPosition((p).x, (p).y, (p).z);  \
        appendEffectWord((p).color)
        APPEND_QUAD(panel.v, APPEND_COLOR);
#undef APPEND_COLOR
        endEffect();
    }
}
