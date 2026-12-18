#include "skill_demo.h"
#include "linkage.h"
#include "packet_api.h"

DATA_SECTION short demoFlashPeriod[2] = {20, 17};
DATA_SECTION short demoFlashTime[2] = {180, 153};

Task *createSkillFlash(SkillDisplay *display)
{
    DemoOverlay *overlay = (DemoOverlay *)createTask(updateSkillFlash, 23000, sizeof(DemoOverlay), "SSDfl");
    if (overlay) {
        overlay->alternate = drawSkillFlash;
        overlay->group = 3;
        overlay->display = display;
        overlay->phase = 0;
    }
    return overlay;
}

void updateSkillFlash(void *task)
{
    DemoOverlay *pulseLayer = (DemoOverlay *)task;
    SkillDisplay *parent = pulseLayer->display;
    short end = demoHold[DEMO_RATE] + demoFade[DEMO_RATE];
    short cycle = demoFlashPeriod[DEMO_RATE];
    short halfPulse = cycle >> 1;
    if ((stageSignals & EndStage) || (pulseLayer->phase >= 10 && !pulseLayer->frames)) {
        destroyTask((Task *)task);
        return;
    }
    if (parent->reveal && pulseLayer->phase < 10)
        pulseLayer->phase = 10;
    switch (pulseLayer->phase) {
    case 0:
        if (parent->frame <= demoDuration[DEMO_RATE] - demoVoiceDelay[DEMO_RATE]) {
            pulseLayer->frames = demoFlashTime[DEMO_RATE];
            ++pulseLayer->phase;
        }
        break;
    case 1:
        if (pulseLayer->frames % cycle >= halfPulse)
            pulseLayer->alpha = (pulseLayer->frames % cycle - halfPulse) * 20;
        else
            pulseLayer->alpha = 0;
        if (pulseLayer->frames)
            --pulseLayer->frames;
        else
            ++pulseLayer->phase;
        break;
    case 2:
        pulseLayer->alpha = 0;
        if (parent->frame <= end + 60) {
            pulseLayer->frames = 0;
            ++pulseLayer->phase;
        }
        break;
    case 3:
        pulseLayer->alpha = pulseLayer->frames << 2;
        if (pulseLayer->frames < 60)
            ++pulseLayer->frames;
        break;
    case 10:
        pulseLayer->frames = 15;
        ++pulseLayer->phase;
        // Fall through. The reveal starts with five fully opaque frames.
    case 11:
        if (pulseLayer->frames > 10)
            pulseLayer->alpha = 255;
        else
            pulseLayer->alpha = pulseLayer->frames * 24;
        if (pulseLayer->frames)
            --pulseLayer->frames;
        break;
    }
    drawSkillFlash(task);
}

void drawSkillFlash(void *task)
{
    DemoOverlay *overlay = (DemoOverlay *)task;
    SkillDisplay *show = overlay->display;
    if (!overlay->phase)
        return;
    drawScreenQuad(0, ((unsigned)overlay->alpha << 24) | 0x808080, 1, 1);
}

Task *createSkillBackdrop(SkillDisplay *display)
{
    DemoOverlay *overlay = (DemoOverlay *)createTask(updateSkillBackdrop, 23001, sizeof(DemoOverlay), "SSDfl");
    if (overlay) {
        overlay->alternate = drawSkillBackdrop;
        overlay->group = 3;
        overlay->display = display;
        overlay->phase = 0;
    }
    return overlay;
}

void updateSkillBackdrop(void *task)
{
    DemoOverlay *overlay = (DemoOverlay *)task;
    SkillDisplay *show = overlay->display;
    if ((stageSignals & EndStage) || show->frame <= 1) {
        destroyTask((Task *)task);
        return;
    }
    switch (overlay->phase) {
    case 0:
        if (show->reveal)
            ++overlay->phase;
        break;
    case 1:
        if (show->frame >= demoHold[DEMO_RATE] - 15)
            overlay->alpha = (demoHold[DEMO_RATE] - show->frame) << 3;
        else if (show->frame < 15)
            overlay->alpha = show->frame << 3;
        else
            overlay->alpha = 128;
        drawSkillBackdrop(task);
        break;
    }
}

void drawSkillBackdrop(void *task)
{
    DemoOverlay *overlay = (DemoOverlay *)task;
    SkillDisplay *show = overlay->display;
    if (!show->reveal)
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 28);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    submitSkillBackdrop(overlay);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 0);
}

void submitSkillBackdrop(DemoOverlay *overlay)
{
    TexturedPacket quad;
    quad.position[0].x = quad.position[2].x = 0x6c00;
    quad.position[1].x = quad.position[3].x = 0x9400;
    quad.position[0].y = quad.position[1].y = 0x7900;
    quad.position[2].y = quad.position[3].y = 0x8700;
    quad.position[0].z = quad.position[1].z = quad.position[2].z = quad.position[3].z = 0xffffff;
    quad.uv[0].u = quad.uv[2].u = 8;
    quad.uv[1].u = quad.uv[3].u = quad.uv[0].u + 10224;
    quad.uv[0].v = quad.uv[1].v = 8;
    quad.uv[2].v = quad.uv[3].v = quad.uv[0].v + 7152;
    quad.flags = FixedUV | EnableBlend;
    quad.color[0].rgba = ((unsigned)overlay->alpha << 24) | 0x808080;
    prepareSprite((SpritePacket *)&quad, 4);
    packetCursor = submitTexturedQuad(packetCursor, &quad);
}
