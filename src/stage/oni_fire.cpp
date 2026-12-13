#include "oni_effect.h"
#include "screen.h"
#include "wind.h"

OniFire *createOniFire(ModelLighting *model, float *health)
{
    int i;
    OniMirror *mirror = (OniMirror *)createTask(updateOniMirror, 23000, sizeof(OniMirror), "oniMr");
    OniFire *fire;
    if (mirror) {
        mirror->alternate = drawOniMirror;
        mirror->group = 17;
        mirror->model = model;
        mirror->health = health;
        mirror->stop = 0;
        for (i = 0; i < 10; ++i)
            mirror->phase[i] = 0;
    }
    fire = (OniFire *)createTask(updateOniFire, 23000, sizeof(OniFire), "oniFr");
    if (fire) {
        fire->alternate = drawOniFire;
        fire->group = 17;
        fire->model = model;
        fire->health = health;
        fire->stop = 0;
        for (i = 0; i < 20; ++i)
            fire->phase[i] = 0;
    }
    return fire;
}

void updateOniFire(void *data)
{
    OniFire *current = (OniFire *)data;
    int i;
    Vec4 delta;
#define ONI_FLAME
#include "oni_particles.inl"
#undef ONI_FLAME
    drawOniFire(data);
}

void drawOniFire(void *data)
{
    OniFire *current = (OniFire *)data;
    int count = 1, i;
    if (!oniEffectVisible(current->model, *current->health))
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderOniFire(current, i);
}

void updateOniMirror(void *data)
{
    OniMirror *current = (OniMirror *)data;
    int i;
    Vec4 delta;
#include "oni_particles.inl"
    drawOniMirror(data);
}

void drawOniMirror(void *data)
{
    OniMirror *current = (OniMirror *)data;
    int count = 1, i;
    if (!oniEffectVisible(current->model, *current->health))
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderOniMirror(current, i);
}
