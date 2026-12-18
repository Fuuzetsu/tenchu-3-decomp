#include "stage_hud.h"
#include "controller.h"
#include "game_math.h"
#include "stealth_gauge.h"

#define REMOTE_GAUGE(bar) \
    (isSessionConnected() && \
     !((!bar->owner->player && isSessionHost()) || (bar->owner->player == 1 && !isSessionHost())))

#define BEGIN_GAUGE() \
    packetCursor = resetPacketBlend(packetCursor); \
    packetCursor = clearPacketTexture(packetCursor); \
    packetCursor = setPacketTexture(packetCursor, 1); \
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent); \
    packetCursor = packetStatePair(packetCursor, 0, 1)

#define END_GAUGE() \
    packetCursor = packetStatePair(packetCursor, 1, 1); \
    packetCursor = packetState(packetCursor, 1)

void drawPlayerGauge(PlayerGauge *bar)
{
    int width;
    float pixels;
    if (!showStageOverlay())
        return;
    if (REMOTE_GAUGE(bar))
        return;
    BEGIN_GAUGE();
    if (!bar->hidden) {
        pixels = 0.88f * bar->health;
        if (pixels < 1.0f)
            pixels = 1.0f;
        width = truncateFloat(pixels);
        bar->sprite.corners[0].x = (bar->x + 1728) << 4;
        bar->sprite.corners[0].y = (bar->y + 1936) << 4;
        bar->sprite.corners[1].x = (width + bar->x + 1728) << 4;
        bar->sprite.corners[1].y = (bar->y + 1944) << 4;
        prepareSprite(&bar->sprite, 2);
        if (playerStatus[bar->player] & 16) {
            bar->sprite.uv[0].u = 4;
            bar->sprite.uv[0].v = 98;
            bar->sprite.uv[1].v = 109;
            bar->sprite.rgba = 0x800000f0;
        } else if ((playerStatus[bar->player] & 32) || (playerStatus[bar->player] & 1)) {
            bar->sprite.uv[0].u = 4;
            bar->sprite.uv[0].v = 98;
            bar->sprite.uv[1].v = 109;
            bar->sprite.rgba = 0x8000f000;
        } else {
            bar->sprite.uv[0].u = 4;
            bar->sprite.uv[0].v = 98;
            bar->sprite.uv[1].v = 109;
            bar->sprite.rgba = 0x800000f0;
        }
        bar->sprite.uv[1].u = (bar->sprite.uv[0].u + width) << 4;
        bar->sprite.uv[1].v = bar->sprite.uv[1].v << 4;
        bar->sprite.uv[0].u = bar->sprite.uv[0].u << 4;
        bar->sprite.uv[0].v = bar->sprite.uv[0].v << 4;
        bar->sprite.corners[0].z = 0xffffef;
        packetCursor = submitSprite(packetCursor, &bar->sprite);
        bar->sprite.rgba = 0x80808080;
    }
    packetCursor = setPacketTexture(packetCursor, 3);
    drawHealthNumber(&bar->sprite, bar->x + 56, bar->y + 9, (int)bar->health, 0);
    if (bar->owner->alert == 1)
        drawHealthNumber(&bar->sprite, bar->x - 37, bar->y + 8, truncateFloat(bar->owner->proximity), 1);
    END_GAUGE();
}

void redrawPlayerGauge(void *task)
{
    PlayerGauge *bar = (PlayerGauge *)task;
    if (healthAfterChange[bar->player] <= 0.0f)
        return;
    drawPlayerGauge(bar);
}

void updatePlayerGauge(void *task)
{
    PlayerGauge *bar = (PlayerGauge *)task;
    if (bar->owner->closing) {
        destroyTask((Task *)task);
        return;
    }
    switch (bar->phase) {
    case 0:
        bar->sprite.flags = 0x118;
        bar->sprite.flags |= EnableBlend;
        bar->sprite.corners[0].z = 0xfffffe;
        bar->frames = 0;
        ++bar->phase;
    }
    if (healthAfterChange[bar->player] > bar->health) {
        if (healthBeforeChange[bar->player] != healthAfterChange[bar->player])
            bar->health = healthAfterChange[bar->player];
        else
            bar->health += 1.0f;
    } else {
        bar->health = healthAfterChange[bar->player];
    }
    if (bar->health > 100.0f)
        bar->health = 100.0f;
    if (!showStageOverlay())
        return;
    if (healthAfterChange[bar->player] <= 0.0f) {
        bar->hidden = 1;
        return;
    }
    bar->hidden = 0;
    if (healthAfterChange[bar->player] <= 20.0f) {
        if (bar->frames > 4)
            bar->frames = 0;
        if (bar->frames < 2)
            bar->sprite.rgba = 0x80808080;
        else
            bar->sprite.rgba = 0x50808080;
        ++bar->frames;
    } else {
        bar->sprite.rgba = 0x80808080;
    }
    drawPlayerGauge(bar);
}

// The trail starts at the old health, flashes twice and holds for 30 frames
// before losing one point per frame until it meets the current health.
void updateDamageTrail(void *task)
{
    float pixels;
    int right, newWidth;
    PlayerGauge *bar = (PlayerGauge *)task;
    if (bar->owner->closing) {
        destroyTask((Task *)task);
        return;
    }
    switch (bar->phase) {
    case 0:
        bar->sprite.flags = 0x108;
        bar->sprite.flags |= EnableBlend;
        bar->sprite.corners[0].z = 0xfffffe;
        bar->frames = 0;
        ++bar->phase;
        break;
    case 1:
        if (bar->health > healthAfterChange[bar->player]) {
            bar->frames = 30;
            bar->flash = 0;
            ++bar->phase;
        } else {
            bar->health = healthAfterChange[bar->player];
            return;
        }
        break;
    case 2:
        if (!bar->frames)
            bar->health -= 1.0f;
        else
            --bar->frames;
        if (bar->health <= healthAfterChange[bar->player]) {
            bar->health = healthAfterChange[bar->player];
            --bar->phase;
            bar->hidden = 1;
            playerStatus[bar->player] &= ~0x30;
            return;
        }
        break;
    }
    bar->hidden = 0;
    if (bar->flash < 2) {
        bar->sprite.rgba = 0x80000000;
        ++bar->flash;
        bar->fade = 255;
    } else {
        if (bar->fade) {
            bar->fade -= 12;
            if (bar->fade < 0)
                bar->fade = 0;
        }
        if (playerStatus[bar->player] & 32)
            bar->sprite.rgba = bar->fade | 0x8000ff00 | (bar->fade << 16);
        else
            bar->sprite.rgba = (bar->fade << 8) | 0x800000ff | (bar->fade << 16);
    }
    pixels = 0.88f * healthAfterChange[bar->player];
    if (pixels < 0.0f)
        pixels = 0.0f;
    newWidth = truncateFloat(pixels);
    bar->sprite.corners[0].x = newWidth + bar->x;
    pixels = 0.88f * bar->health;
    right = truncateFloat(pixels);
    bar->sprite.corners[1].x = right + bar->x;
    if (bar->health < 0.0f)
        bar->health = 0.0f;
    bar->sprite.corners[0].y = bar->y;
    bar->sprite.corners[1].y = bar->y + 8;
    bar->sprite.corners[0].x <<= 4;
    bar->sprite.corners[1].x <<= 4;
    bar->sprite.corners[0].y <<= 4;
    bar->sprite.corners[1].y <<= 4;
    prepareSprite(&bar->sprite, 2);
    bar->sprite.uv[0].u = 0x4a0;
    bar->sprite.uv[0].v = 0x500;
    bar->sprite.uv[1].u = 0x4d0;
    bar->sprite.uv[1].v = 0x530;
    if (!showStageOverlay())
        return;
    if (REMOTE_GAUGE(bar))
        return;
    BEGIN_GAUGE();
    packetCursor = submitSprite(packetCursor, &bar->sprite);
    END_GAUGE();
}

void redrawDamageTrail(void *task)
{
    PlayerGauge *bar = (PlayerGauge *)task;
    if (bar->hidden)
        return;
    if (REMOTE_GAUGE(bar))
        return;
    BEGIN_GAUGE();
    packetCursor = submitSprite(packetCursor, &bar->sprite);
    END_GAUGE();
}
