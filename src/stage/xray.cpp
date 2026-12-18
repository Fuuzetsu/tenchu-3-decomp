#include "xray.h"
#include "screen.h"
#include "draw_queue.h"
#include "game_state.h"
#include "input.h"
#include "linkage.h"
#include "math_api.h"
#include "packet_api.h"

DATA_SECTION float xrayWidth[7] = {64, 44, 32, 56, 64, 64, 64};
DATA_SECTION float xrayHeight[7] = {64, 76, 44, 64, 64, 64, 80};
DATA_SECTION int xrayU[7] = {2048, 0, 768, 0, 1024, 2048, 3072};
DATA_SECTION int xrayV[7] = {2048, 1024, 1024, 3072, 3072, 0, 0};
DATA_SECTION float xrayScale[7] = {7, 5, 7, 7, 7, 7, 6};

Task *createXRay(short type)
{
    if (gameFlags & SplitScreen)
        return 0;
    XRay *effect = (XRay *)createTask(updateXRay, 23000, sizeof(XRay), "XRay");
    if (effect) {
        effect->alternate = drawXRay;
        effect->group = 3;
        effect->type = type;
        switch (type) {
        case 0: effect->life = 60; break;
        case 1:
        case 2: effect->life = 20; break;
        default: effect->life = 30; break;
        }
        effect->background.phase = 0;
        effect->moving.phase = 0;
        effect->moving.unknown2c = 0;
        effect->second.phase = 0;
        effect->second.unknown2c = 0;
        effect->mask.phase = 0;
        effect->mask.unknown2c = 0;
        setGameplaySuspension(1);
        timerFlags |= 1;
    }
    return effect;
}

void updateXRay(void *task)
{
    XRay *effect = (XRay *)task;
    if ((stageSignals & EndStage) || !effect->life || (remapButtons(releasedButtons[0], 0) & ButtonB)) {
        setGameplaySuspension(0);
        timerFlags &= ~1;
        destroyTask((Task *)task);
        return;
    }
    if (effect->life)
        --effect->life;
    updateXRayBackground(effect, &effect->background);
    updateXRayMoving(effect, &effect->moving);
    updateXRaySecond(effect, &effect->second);
    updateXRayMask(effect, &effect->mask);
    drawXRay(task);
}

void drawXRay(void *task)
{
    XRay *effect = (XRay *)task;
    ApiMatrix transform;
    ScreenPoint v[4];
    apiIdentity(&transform);
    v[0].x = v[2].x = 0.0f;
    v[1].x = v[3].x = 640.0f;
    v[0].y = v[1].y = 0.0f;
    v[2].y = v[3].y = 480.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 0xfffffc / 150994944.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0xff000000;
    setPacketBlend(0, PacketTranslucent);
    drawQueue.screenQuad(v);
    selectPacketLayer(3, 1);
    if (effect->type == 1) {
        drawXRayMoving(effect, &effect->moving);
        drawXRayBackground(effect, &effect->background);
    } else {
        drawXRayBackground(effect, &effect->background);
        drawXRayMoving(effect, &effect->moving);
    }
    drawXRaySecond(effect, &effect->second);
    drawXRayMask(effect, &effect->mask);
}
