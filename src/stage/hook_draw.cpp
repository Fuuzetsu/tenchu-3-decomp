#include "hook_strip.h"
#include "send_effect.h"

#define RECORD_HOOK(start, end)                         \
    if (onlineSessionActive() && isSessionHost()) {      \
        LongEffect event;                               \
        memset(&event, 0, sizeof(event));                \
        event.type = 34;                                \
        packEffectPosition(event.value, start);          \
        packEffectPosition(&event.value[3], end);        \
        recordEffect(&event, 1);                        \
    }

void returningHookOffset(WorldItem *hook, Vec4 *offset, float *phaseX, float *phaseZ)
{
    float heading = FLOAT_COMPONENT(hook->owner->rotation.y);
    float lateral = wrapAngle(heading + 1.5707964f);
    offset->y = 0.0f;
    offset->x = sine(*phaseX) * 20.0f;
    offset->z = sine(*phaseZ) * 20.0f;
    *phaseX += 0.034906585f;
    *phaseZ += 0.06981317f;
    *phaseX = wrapAngle(*phaseX);
    *phaseZ = wrapAngle(*phaseZ);
}

void drawReturningHook(void *data)
{
    WorldItem *hook = (WorldItem *)data;
    float phaseX = 0.0f, phaseZ = 0.0f;
    ApiMatrix world, view;
    if (0.0f >= hook->reel.frames)
        return;

    // The alternate draw retains the original step and phase calculations,
    // then starts both horizontal waves at zero on every redraw.
    float step = 1.0f;
    float remaining = hook->reel.frames * step;
    Vec4 delta;
    scaleXYZ(&delta, &hook->velocity, hook->speed / step);
    delta.w = 0.0f;
    float interval = hook->reel.interval / step;
    Vec4 saved, point;
    copyVector(&saved, &hook->reel.anchor);
    copyVector(&point, &hook->lighting.position);
    int index = 0;
    float phase = FLOAT_COMPONENT(hook->reel.phase);
    float phaseY = FLOAT_COMPONENT(hook->reel.phaseY);
    float lateral = FLOAT_COMPONENT(hook->reel.lateral);
    float terminal = FLOAT_COMPONENT(hook->reel.terminalPhase);
    BEGIN_HOOK_STRIP(0);
    Vec4 last, offset;
    int written;
    while (remaining > 0.0f) {
        copyVector(&last, &point);
        point.w = 1.0f;
        APPEND_HOOK_VERTEX();
        returningHookOffset(hook, &offset, &phaseX, &phaseZ);
        addPosition(&point, &offset);
        ++index;
        remaining -= 1.0f;
    }
    appendEffectWord(index);
    endEffect();
    RECORD_HOOK(&((WorldItem *)data)->lighting.position, &last)
}

void redrawReturningHook(void *data)
{
    WorldItem *hook = (WorldItem *)data;
    drawItemModel(hook);
    drawReturningHook(hook);
}

void drawOutgoingHook(void *data)
{
    WorldItem *hook = (WorldItem *)data;
    ApiMatrix world, view;
    int screen = gameFlags & SplitScreen ? 1 : 0;
    Vec4 last;
    do {
        float remaining = 800.0f / (gameFlags & Timing50Hz ? 57.6f : 48.0f);
        Vec4 saved, point, offset;
        copyVector(&saved, &hook->reel.anchor);
        copyVector(&point, &hook->reel.anchor);
        int index = 0;
        float lateral = 2.0f, lift = 2.0f;
        int written;
        BEGIN_HOOK_STRIP(screen);
        while (remaining > hook->reel.frames) {
            copyVector(&last, &point);
            point.w = 1.0f;
            APPEND_HOOK_VERTEX();
            hookDisplacement(hook, &offset, &lateral, &lift);
            addPosition(&point, &offset);
            point.w = 1.0f;
            ++index;
            remaining -= 1.0f;
        }
        appendEffectWord(index);
        endEffect();
    } while (screen-- > 0);
    RECORD_HOOK(&hook->reel.anchor, &last)
}

void redrawOutgoingHook(void *data)
{
    WorldItem *hook = (WorldItem *)data;
    drawItemModel(hook);
    drawOutgoingHook(hook);
}
