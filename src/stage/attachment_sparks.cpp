#include "attachment.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"

extern int effectViewIndex;

void createTuba(EquipmentAttachment *item)
{
    TubaSparks *current = (TubaSparks *)createTask(updateTuba, 0x59d8, sizeof(TubaSparks), "eTuba");
    int i;
    if (current) {
        current->alternate = drawTuba;
        current->group = 17;
        current->item = item;
        current->life = 120;
        for (i = 0; i < 50; ++i)
            current->phase[i] = 0;
    }
}

#define LAST_SAMPLE s.current->item->trail[(s.current->item->trailIndex - 1) & 7]

void updateTuba(void *data)
{
    struct {
        float blue, red;
        Vec4 length;
        int i;
        Vec4 color;
        TubaSparks *current;
        Vec4 origin;
    } s;
    float green;
    s.current = (TubaSparks *)data;
    s.red = 2.55f;
    green = 2.45f;
    s.blue = 1.9f;
    if ((stageSignals & 1) || !s.current->life ||
        (s.current->item->parentModel->renderFlags & 0x10000400)) {
        s.current->item->parentModel->renderFlags &= ~0x10000000;
        destroyTask((Task *)data);
        return;
    }
    subtractPosition(&s.origin, &LAST_SAMPLE[1], &LAST_SAMPLE[0]);
    scaleXYZInPlace(&s.origin, 0.1f);
    addDisplacement(&s.origin, &s.origin, &LAST_SAMPLE[0]);
    for (s.i = 0; s.i < 50; ++s.i) {
        switch (s.current->phase[s.i]) {
        case 0:
            if (s.i < 10) {
                s.current->velocity[s.i].x = (randomUnit() + -0.5f) * 10;
                s.current->velocity[s.i].y = (randomUnit() + -0.7f) * 10;
                s.current->velocity[s.i].z = (randomUnit() + -0.5f) * 10;
                s.current->velocity[s.i].w = 0;
                addVector(&s.current->head[s.i], &s.origin, &s.current->velocity[s.i]);
                subtractVector(&s.current->tail[s.i], &s.current->head[s.i], &s.current->velocity[s.i]);
                s.current->headAlpha[s.i] = 180;
                s.current->tailAlpha[s.i] = 150;
            } else {
                s.current->velocity[s.i].x = (randomUnit() + -0.5f) * 15;
                s.current->velocity[s.i].y = (randomUnit() + -0.5f) * 15;
                s.current->velocity[s.i].z = (randomUnit() + -0.5f) * 15;
                s.current->velocity[s.i].w = 0;
                addVector(&s.current->head[s.i], &s.origin, &s.current->velocity[s.i]);
                copyVector(&s.current->tail[s.i], &s.origin);
                s.current->headAlpha[s.i] = 180;
                s.current->tailAlpha[s.i] = 100;
            }
            s.current->timer[s.i] = randomBelow(60);
            ++s.current->phase[s.i];
            break;
        case 1:
            if (s.i < 10) {
                s.current->velocity[s.i].y += 0.3f;
                addVector(&s.current->head[s.i], &s.current->head[s.i], &s.current->velocity[s.i]);
                subtractVector(&s.current->tail[s.i], &s.current->head[s.i], &s.current->velocity[s.i]);
                if (s.current->headAlpha[s.i] > 0)
                    s.current->headAlpha[s.i] -= 10;
                if (s.current->tailAlpha[s.i] > 0)
                    s.current->tailAlpha[s.i] -= 10;
            } else {
                scaleXYZ(&s.current->velocity[s.i], &s.current->velocity[s.i], 0.9f);
                addVector(&s.current->head[s.i], &s.current->head[s.i], &s.current->velocity[s.i]);
                scaleXYZ(&s.length, &s.current->velocity[s.i], 2);
                subtractVector(&s.current->tail[s.i], &s.current->head[s.i], &s.length);
                if (s.current->headAlpha[s.i] > 0)
                    s.current->headAlpha[s.i] -= 5;
                if (s.current->tailAlpha[s.i] > 0)
                    s.current->tailAlpha[s.i] -= 5;
            }
            if (s.current->timer[s.i])
                --s.current->timer[s.i];
            else
                s.current->phase[s.i] = 0;
        }
    }
    if (s.current->life)
        --s.current->life;
    s.red = s.current->tailAlpha[0] * 0.01f * s.red;
    green = s.current->tailAlpha[0] * 0.01f * green;
    s.blue = s.current->tailAlpha[0] * 0.01f * s.blue;
    s.color.x = FLOAT_COMPONENT(s.red);
    s.color.y = FLOAT_COMPONENT(green);
    s.color.z = FLOAT_COMPONENT(s.blue);
    s.color.w = 0.5f;
    addDynamicLight(&s.origin, &s.color, 50, 1, 0);
    drawTuba(data);
}

void drawTuba(void *data)
{
    TubaSparks *current = (TubaSparks *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        drawTubaLines(current);
    }
}

void drawTubaLines(TubaSparks *sparks)
{
    ApiMatrix view, world;
    struct {
        ScreenPoint tail, head;
        int count, i;
    } s;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
    appendEffectFloat(0);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&world);
    s.i = 0;
    s.count = 0;
    for (; s.i < 50; ++s.i) {
        if (!sparks->phase[s.i])
            continue;
        if (!sparks->timer[s.i])
            continue;
        s.tail.x = FLOAT_COMPONENT(sparks->tail[s.i].x);
        s.tail.y = -sparks->tail[s.i].y;
        s.tail.z = FLOAT_COMPONENT(sparks->tail[s.i].z);
        s.head.x = FLOAT_COMPONENT(sparks->head[s.i].x);
        s.head.y = -sparks->head[s.i].y;
        s.head.z = FLOAT_COMPONENT(sparks->head[s.i].z);
        s.tail.color = (unsigned(sparks->tailAlpha[s.i]) << 24) | 0xbef6ff;
        s.head.color = (unsigned(sparks->headAlpha[s.i]) << 24) | 0xbef6ff;
        APPEND_SOLID_VERTEX(s.tail);
        APPEND_SOLID_VERTEX(s.head);
        ++s.count;
    }
    appendEffectWord(s.count);
    endEffect();
}
