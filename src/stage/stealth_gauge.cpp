#include "stealth_gauge.h"
#include "audio.h"
#include "camera_control.h"
#include "character.h"
#include "packet_api.h"
#include "screen.h"

#define SYMBOL_DURATION truncateFloat(((gameFlags & Timing50Hz) ? 50 : 60) * 2.0f)

void addStealthGauge(short amount, short player)
{
    unsigned short current = missionStats[player].stealthGauge;
    GaugeAward *award;
    if (gameFlags & SplitScreen)
        return;
    if (currentStage >= 10 && currentStage <= 15)
        return;
    if (currentStage >= 20 && currentStage <= 27)
        return;

    award = (GaugeAward *)createTask(updateGaugeAward, 0, sizeof(GaugeAward), "SSget");
    if (award) {
        award->alternate = drawGaugeAward;
        award->group = 3;
        if (current + amount > MaxStealthGauge)
            award->points = MaxStealthGauge - current;
        else
            award->points = amount;
        if (currentStage == 17 || missionStats[0].character == Tesshu)
            award->points = 0;
        award->symbols = (current + award->points) / PointsPerSymbol - current / PointsPerSymbol;
        award->index = missionStats[player].stealthGauge / PointsPerSymbol;
        if (award->symbols)
            award->remaining = SYMBOL_DURATION + (award->symbols - 1) * 10;
        else
            award->remaining = 60;
        award->player = player;
        award->unknown2c = 0;
        award->phase = 0;
        raiseGauge(award->points, award->player);
        pauseActors();
        timerFlags |= 1;
    }
}

void updateGaugeAward(void *task)
{
    GaugeAward *award = (GaugeAward *)task;
    if ((stageSignals & EndStage) || !award->remaining || (remapButtons(releasedButtons[0], 0) & ButtonB)) {
        resumeActors();
        timerFlags &= ~1;
        if (missionStats[award->player].stealthGauge == MaxStealthGauge &&
            !(activeSkills[award->player] & currentSkill(award->player)))
            startSkillDemo(0);
        allowActorEvents();
        destroyTask((Task *)task);
        return;
    }

    switch (award->phase) {
    case 0:
        playEffect(43, 0);
        shakeCamera(-1, 4, 0, &playerActors[award->player]->stagePosition);
        if (award->symbols > 1)
            award->interval = 10;
        else
            award->interval = SYMBOL_DURATION;
        if (award->symbols) {
            updateGaugeShadow(award, &award->shadow);
            updateGaugeBurst(award, &award->burst);
            updateGaugeGlow(award, &award->glow);
            updateGaugeGlyph(award, &award->glyph);
        }
        ++award->phase;
        break;
    default:
        if (!award->interval) {
            --award->symbols;
            if (award->symbols)
                award->phase = 0;
            if (award->index < LastSymbol)
                ++award->index;
            break;
        }
        if (award->symbols) {
            updateGaugeShadow(award, &award->shadow);
            updateGaugeBurst(award, &award->burst);
            updateGaugeGlow(award, &award->glow);
            updateGaugeGlyph(award, &award->glyph);
        }
        break;
    }
    drawGaugeAward(task);
    if (award->interval)
        --award->interval;
    if (award->remaining)
        --award->remaining;
}

void drawGaugeAward(void *task)
{
    GaugeAward *award = (GaugeAward *)task;
    shakePlayerView(0);
    if (award->symbols) {
        selectPacketLayer(3, 1);
        drawGaugeShadow(award, &award->shadow);
        if (award->symbols == 1)
            drawGaugeBurst(award, &award->burst);
        drawGaugeGlow(award, &award->glow);
        drawGaugeGlyph(award, &award->glyph);
    }
}

void updateGaugeGlow(GaugeAward *award, GaugeGlyph *glow)
{
    switch (award->phase) {
    case 0:
        glow->alpha = 120;
        glow->fade = -glow->alpha / award->interval;
        break;
    default:
        glow->alpha += glow->fade;
        break;
    }
}

void updateGaugeGlyph(GaugeAward *award, GaugeGlyph *glyph)
{
    switch (award->phase) {
    case 0:
        glyph->alpha = 128;
        glyph->x = -3200;
        glyph->y = -1600;
        glyph->spread = 3200;
        break;
    default:
        if (glyph->x < 0)
            glyph->x += 320;
        if (glyph->y < 0)
            glyph->y += 160;
        if (glyph->spread > 0)
            glyph->spread -= 320;
        break;
    }
}

void updateGaugeBurst(GaugeAward *award, GaugeBurst *burst)
{
    switch (award->phase) {
    case 0:
        burst->centerX = 1928.0f;
        burst->centerY = 2048.0f;
        burst->x = 1828.0f;
        burst->y = 1908.0f;
        burst->dx = 0.2f;
        burst->dy = 0.0f;
        burst->alpha = 0;
        break;
    case 1:
        if (award->interval <= SYMBOL_DURATION - 10) {
            burst->alpha = 48;
            burst->fade = 1;
            ++award->phase;
        }
        break;
    case 2:
        burst->dx += 0.01f;
        burst->centerX += burst->dx;
        burst->centerY += burst->dy;
        burst->x -= burst->dx * 4.0f;
        burst->y -= burst->dy * 2.0f;
        if (award->interval % 2 && burst->alpha >= burst->fade)
            burst->alpha -= burst->fade;
        break;
    }
}

void updateGaugeShadow(GaugeAward *award, GaugeGlyph *shadow)
{
    switch (award->phase) {
    case 0:
        shadow->alpha = 0;
        shadow->fade = 1;
        shadow->x = -480;
        shadow->y = 80;
        break;
    default:
        if (award->interval % 2 && award->interval > 30)
            shadow->x += 16;
        if (award->interval % 2 && shadow->alpha < 112)
            shadow->alpha += shadow->fade;
        break;
    }
}

GaugeChange *raiseGauge(short amount, short player)
{
    GaugeChange *display = (GaugeChange *)createTask(updateGaugeIncrease, 23000, sizeof(GaugeChange), "SSpls");
    if (display) {
        display->alternate = drawGaugeIncrease;
        display->group = 3;
        if (missionStats[player].stealthGauge + amount >= MaxStealthGauge)
            missionStats[player].stealthGauge = MaxStealthGauge;
        else
            missionStats[player].stealthGauge += amount;
        display->player = player;
        display->phase = 0;
        blockActorEvents();
    }
    return display;
}

void updateGaugeIncrease(void *task)
{
    GaugeChange *display = (GaugeChange *)task;
    if ((stageSignals & EndStage) ||
        missionStats[display->player].displayedGauge >= missionStats[display->player].stealthGauge) {
        destroyTask((Task *)task);
        return;
    }
    switch (display->phase) {
    case 0:
        display->frames = 5;
        display->offset = display->frames * 10 + 12;
        display->alpha = 0;
        ++display->phase;
        break;
    case 1:
        display->offset -= 10;
        display->alpha += 4;
        if (display->frames) {
            --display->frames;
            break;
        }
        ++missionStats[display->player].displayedGauge;
        display->phase = 0;
        break;
    }
    drawGaugeIncrease(task);
}

void drawGaugeIncrease(void *task)
{
    GaugeChange *display = (GaugeChange *)task;
    selectPacketLayer(6, 1);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 8);
    packetCursor = setPacketBlend(packetCursor, PacketAdditive);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}

GaugeChange *lowerGauge(short amount, short player)
{
    GaugeChange *display;
    int index;
    if (gameFlags & SplitScreen)
        return 0;
    if (currentStage >= 10 && currentStage <= 15)
        return 0;
    if (currentStage >= 20 && currentStage <= 27)
        return 0;
    if (!missionStats[player].stealthGauge)
        return 0;

    display = (GaugeChange *)createTask(updateGaugeDecrease, 23000, sizeof(GaugeChange), "SSmns");
    if (display) {
        display->alternate = emptyTask;
        display->group = 3;
        if (amount <= 0 || amount > missionStats[player].stealthGauge)
            missionStats[player].stealthGauge = 0;
        else
            missionStats[player].stealthGauge -= amount;
        display->player = player;
        display->phase = 0;
        index = missionStats[player].displayedGauge / PointsPerSymbol;
        if (!(missionStats[player].displayedGauge % PointsPerSymbol))
            --index;
        scatterGaugeSymbol(index);
    }
    return display;
}

void updateGaugeDecrease(void *task)
{
    GaugeChange *display = (GaugeChange *)task;
    if ((stageSignals & EndStage) ||
        missionStats[display->player].displayedGauge <= missionStats[display->player].stealthGauge) {
        destroyTask((Task *)task);
        return;
    }

    switch (display->phase) {
    case 0:
        display->frames = 3;
        ++display->phase;
        break;
    case 1:
        if (display->frames) {
            --display->frames;
            break;
        }
        --missionStats[display->player].displayedGauge;
        display->phase = 0;
        if (!(missionStats[display->player].displayedGauge % PointsPerSymbol) &&
            missionStats[display->player].displayedGauge &&
            missionStats[display->player].displayedGauge > missionStats[display->player].stealthGauge)
            scatterGaugeSymbol(missionStats[display->player].displayedGauge / PointsPerSymbol - 1);
        break;
    }
}
