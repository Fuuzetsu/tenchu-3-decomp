#include "draw_queue.h"
#include "fade.h"
#include "loading.h"
#include "packet_api.h"
#include "screen.h"
#include "title.h"

extern SpritePacket *spriteBuffer;

#define SET_DEPTH(points, value) \
    (points)[0].z = (points)[1].z = (points)[2].z = (points)[3].z = (value)
#define SET_COLOR(points, value) \
    (points)[0].color = (points)[1].color = (points)[2].color = (points)[3].color = (value)
#define DRAW_LAYER(depth, tint) \
    SET_DEPTH(v, depth); \
    SET_COLOR(v, toARGB(tint)); \
    drawQueue.screenSprite(v)

// The shadow is submitted first. Move the face up and left relative to it.
#define DRAW_FACE(distance, depth, tint) \
    v[0].x -= distance; \
    v[1].x -= distance; \
    v[2].x -= distance; \
    v[3].x -= distance; \
    v[0].y -= distance; \
    v[1].y -= distance; \
    v[2].y -= distance; \
    v[3].y -= distance; \
    DRAW_LAYER(depth, tint)

void updateLoadingScreen(void *data)
{
    TexturedPacket *mapTexture = (TexturedPacket *)spriteBuffer;
    LoadingScreen *display = (LoadingScreen *)data;
    TrailPoint *blip;
    int index;
    unsigned faceColor, shadowColor;
    Vec4 trailPath[4];
    float invZoom;
    SpritePacket *fullscreen;
    RectPacket *box;

    loadingScreenActive = 1;
    switch (display->phase) {
    case 0:
        startFade(10, FromBlack);
        pulseMenuIndicator(421, 151, 0, 1);
        advanceRoute(display);
        if (display->fromStage >= 29) {
            display->origin.uv[0].u = (256 << 4) + 8;
            display->origin.uv[1].u = (512 << 4) + 8;
            display->origin.uv[0].v = ((display->fromStage - 29) * 24 << 4) + 8;
            display->origin.uv[1].v = ((display->fromStage - 29) * 24 + 24) << 4;
        } else {
            display->origin.uv[0].u = 8;
            display->origin.uv[1].u = (256 << 4) + 8;
            display->origin.uv[0].v = (display->fromStage * 24 << 4) + 8;
            display->origin.uv[1].v = (display->fromStage * 24 + 24) << 4;
        }
        ++display->phase;
        // Fall through.
    case 1:
        display->alpha += 1.0f / 60;
        if (display->alpha < 1)
            break;
        display->phase = 10;
        // Fall through.
    case 10:
        if (advanceRoute(display))
            ++display->phase;
        // Fall through. Even after the stage is ready, wait for the label.
    case 11:
        if (!*display->status)
            break;
        if (display->labelWidth < 256)
            break;
        display->timer = 128;
        ++display->phase;
        // Fall through.
    case 12:
        if (display->timer <= 128)
            display->marker.rgba = (display->marker.rgba & 0xffffff) | ((unsigned)display->timer << 24);
        display->timer -= 2;
        if (display->timer < 0) {
            display->marker.rgba = 0;
            display->timer = 60;
            ++display->phase;
        }
        break;
    case 13:
        if (--display->timer < 0) {
            startFade(60, ToWhite);
            ++display->phase;
        }
        // Fall through.
    case 14:
        display->zoom *= .996f;
        if (display->zoom < .1f)
            display->zoom = .1f;
        if (display->phase == 14) {
            display->alpha -= 1.0f / 60;
            if (display->alpha < 0)
                display->alpha = 0;
            if (fadeComplete())
                display->phase = 100;
        }
        break;
    case 100:
        indicatorGrayscale = 1;
        gameFlags |= 0x1000000;
        loadingScreenActive = 0;
        *display->status = -1;
        destroyTask(display);
        return;
    }
    if ((!(gameFlags & SplitScreen) && currentStage <= 9) || currentStage >= 29) {
        TexturedPoint v[4];
        trailPath[0].x = display->startX;
        trailPath[0].y = display->startY;
        trailPath[1].x = display->startX * .75f + display->targetX * .25f;
        trailPath[1].y = (display->startY + display->targetY) * .5f;
        trailPath[2].x = display->startX * .1f + display->targetX * .9f;
        trailPath[2].y = display->startY * .25f + display->targetY * .75f;
        trailPath[3].x = display->targetX;
        trailPath[3].y = display->targetY;
        if (display->fromStage != 255 && display->phase == 10) {
            ++display->trailTime;
            int sampleIndex = display->trailTime >> 4;
            // Retail uses an inclusive bound. The 300-unit routes finish well before index 256.
            if (sampleIndex <= 256) {
                int span = 0;
                float fraction = display->position * 2;
                Vec4 positionOut;
                if (fraction >= 1) {
                    span = 1;
                    fraction -= 1;
                }
                sampleLoadingTrail(&positionOut, trailPath, fraction, span);
                display->points[sampleIndex].x = positionOut.x;
                display->points[sampleIndex].y = positionOut.y;
                if (display->trailTime & 15)
                    display->points[sampleIndex].size = 5;
                if (sampleIndex >= 2) {
                    display->points[sampleIndex - 2].active = 1;
                    display->angle = wrapAngle(headingXZ(
                        (display->points[sampleIndex - 2].x - display->points[sampleIndex].x) * 10,
                        (display->points[sampleIndex - 2].y - display->points[sampleIndex].y) * 10) - 2.3561945f);
                } else {
                    display->angle = 1000;
                }
            }
        }
        mapTexture->flags = EnableBlend;
        mapTexture->position[0].x = 1728 << 4;
        mapTexture->position[1].x = (1728 + 639) << 4;
        mapTexture->position[2].x = 1728 << 4;
        mapTexture->position[3].x = (1728 + 639) << 4;
        mapTexture->position[0].y = (1936 + 40) << 4;
        mapTexture->position[1].y = (1936 + 40) << 4;
        mapTexture->position[2].y = (1936 + 167) << 4;
        mapTexture->position[3].y = (1936 + 167) << 4;
        if (display->phase < 10) {
            mapTexture->color[0].rgba = mapTexture->color[1].rgba = mapTexture->color[2].rgba = mapTexture->color[3].rgba =
                ((unsigned)(truncateFloat(display->alpha * 128) & 255) << 24) | 0x808080;
        } else {
            mapTexture->color[0].rgba = mapTexture->color[1].rgba = mapTexture->color[2].rgba = mapTexture->color[3].rgba = 0x80808080;
        }
        display->centerX = (display->endX - display->startX) * display->position + display->startX;
        display->centerY = (display->endY - display->startY) * display->position + display->startY;
        mapTexture->st[0].s = mapTexture->st[2].s = (display->centerX - 320 * display->zoom) / 1024;
        mapTexture->st[1].s = mapTexture->st[3].s = (320 * display->zoom + display->centerX) / 1024;
        mapTexture->st[0].t = mapTexture->st[1].t = (display->centerY - 128 * display->zoom) / 819;
        mapTexture->st[2].t = mapTexture->st[3].t = (128 * display->zoom + display->centerY) / 819;
        prepareResultQuad(mapTexture, 4);
        SET_DEPTH(mapTexture->position, 0xffff00);
        mapTexture->color[0].q = mapTexture->color[1].q = mapTexture->color[2].q = mapTexture->color[3].q = 1;
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = packetStatePair(packetCursor, 1, 1);
        packetCursor = setPacketTexture(packetCursor, 17);
        packetCursor = setPacketBlend(packetCursor, PacketClamped);
        packetCursor = submitShadedQuad(packetCursor, mapTexture);
        packetCursor = setPacketTexture(packetCursor, 18);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);

        faceColor = display->marker.rgba;
        shadowColor = faceColor & 0xff000000;
        blip = display->points;
        for (index = 0; index < 256; ++index) {
            if (blip->active) {
                blip->size *= .976f;
                if (blip->size <= 3)
                    blip->size = 3;
                v[0].x = v[2].x = blip->x - blip->size - display->centerX + 324;
                v[1].x = v[3].x = blip->x + blip->size - display->centerX + 324;
                v[0].y = v[1].y = blip->y - blip->size - display->centerY + 244;
                v[2].y = v[3].y = blip->y + blip->size - display->centerY + 244;
                SET_DEPTH(v, .11110941f);
                v[0].u = v[2].u = display->marker.uv[0].u / 8192.0f;
                v[1].u = v[3].u = display->marker.uv[1].u / 8192.0f;
                v[0].v = v[1].v = display->marker.uv[0].v / 4096.0f;
                v[2].v = v[3].v = display->marker.uv[1].v / 4096.0f;
                SET_COLOR(v, toARGB(shadowColor));
                drawQueue.screenSprite(v);
                v[0].x -= 4;
                v[2].x -= 4;
                v[1].x -= 4;
                v[3].x -= 4;
                v[0].y -= 4;
                v[1].y -= 4;
                v[2].y -= 4;
                v[3].y -= 4;
                DRAW_LAYER(.11110947f, faceColor);
            }
            ++blip;
        }
        // There is no arrow until two samples separate the head from the visible trail.
        if (display->angle != 1000) {
            int idx = display->trailTime >> 4;
            float cx = display->points[idx].x - display->centerX + 324;
            float y = display->points[idx].y - display->centerY + 244;
            float sinePart = sine(display->angle) * 19;
            float dx = cosine(display->angle) * 19;
            v[0].x = cx + sinePart;
            v[1].x = cx - dx;
            v[2].x = cx + dx;
            v[3].x = cx - sinePart;
            v[0].y = y + dx;
            v[1].y = y + sinePart;
            v[2].y = y - sinePart;
            v[3].y = y - dx;
            SET_DEPTH(v, .11110941f);
            v[0].u = display->arrow.uv[0].u / 8192.0f;
            v[1].u = display->arrow.uv[1].u / 8192.0f;
            v[2].u = display->arrow.uv[2].u / 8192.0f;
            v[3].u = display->arrow.uv[3].u / 8192.0f;
            v[0].v = display->arrow.uv[0].v / 4096.0f;
            v[1].v = display->arrow.uv[1].v / 4096.0f;
            v[2].v = display->arrow.uv[2].v / 4096.0f;
            v[3].v = display->arrow.uv[3].v / 4096.0f;
            SET_COLOR(v, toARGB(shadowColor));
            drawQueue.screenSprite(v);
            DRAW_FACE(4, .11110947f, faceColor);
        }
        // The label passes reverse the marker's face and shadow colors.
        if ((display->marker.rgba & 0xff000000) == 0x80000000) {
            faceColor = (unsigned)(truncateFloat(display->alpha * 128) & 255) << 24;
            shadowColor = faceColor | 0x808080;
        } else {
            faceColor = 0x80000000;
            shadowColor = 0x80808080;
        }
        invZoom = 1.0f / display->zoom;
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        if (display->phase >= 11) {
            display->labelWidth += 2.5f;
            if (display->labelWidth >= 256)
                display->labelWidth = 256;
            v[0].x = v[2].x = (display->targetX - display->centerX - 128) * invZoom + 320;
            v[1].x = v[3].x = (display->targetX - display->centerX - 128 + display->labelWidth) * invZoom + 320;
            v[0].y = v[1].y = (display->targetY - display->centerY - 36) * invZoom + 240;
            v[2].y = v[3].y = (display->targetY - display->centerY - 12) * invZoom + 240;
            SET_DEPTH(v, .11111101f);
            if (display->toStage >= 29) {
                v[0].u = v[2].u = 256.5f / 512;
                v[1].u = v[3].u = (display->labelWidth + 256.5f) / 512;
                v[0].v = v[1].v = ((display->toStage - 29) * 24.0f + .5f) / 256;
                v[2].v = v[3].v = ((display->toStage - 29) * 24.0f + 24 + .5f) / 256;
            } else {
                v[0].u = v[2].u = .5f / 512;
                v[1].u = v[3].u = display->labelWidth / 512;
                v[0].v = v[1].v = (display->toStage * 24.0f + .5f) / 256;
                v[2].v = v[3].v = (display->toStage * 24.0f + 24 + .5f) / 256;
            }
            SET_COLOR(v, toARGB(faceColor));
            drawQueue.screenSprite(v);
            DRAW_FACE(3, .11111106f, shadowColor);
        }
        if (display->fromStage != 255) {
            if ((display->trailTime >> 4) > 4) {
                shadowColor = (shadowColor & 0xffffff) | ((unsigned)display->originAlpha << 24);
                faceColor = (faceColor & 0xffffff) | ((unsigned)display->originAlpha << 24);
                if (--display->originAlpha < 0)
                    display->originAlpha = 0;
            }
            v[0].x = v[2].x = (display->originX - display->centerX - 128) * invZoom + 320;
            v[1].x = v[3].x = (display->originX - display->centerX + 128) * invZoom + 320;
            v[0].y = v[1].y = (display->originY - display->centerY - 36) * invZoom + 240;
            v[2].y = v[3].y = (display->originY - display->centerY - 12) * invZoom + 240;
            SET_DEPTH(v, .11111101f);
            v[0].u = v[2].u = display->origin.uv[0].u / 8192.0f;
            v[1].u = v[3].u = display->origin.uv[1].u / 8192.0f;
            v[0].v = v[1].v = display->origin.uv[0].v / 4096.0f;
            v[2].v = v[3].v = display->origin.uv[1].v / 4096.0f;
            SET_COLOR(v, toARGB(faceColor));
            drawQueue.screenSprite(v);
            DRAW_FACE(3, .11111106f, shadowColor);
        }
        {
            ScreenPoint bars[4];
            bars[0].x = bars[2].x = (float)((display->bars[0].corners[0].x >> 4) - 1728);
            bars[1].x = bars[3].x = (float)((display->bars[0].corners[1].x >> 4) - 1728);
            bars[0].y = bars[1].y = (float)((display->bars[0].corners[0].y >> 3) - 3856) - 16;
            bars[2].y = bars[3].y = (float)((display->bars[0].corners[1].y >> 3) - 3856);
            SET_DEPTH(bars, .11111108f);
            SET_COLOR(bars, 0xff000000);
            drawQueue.screenQuad(bars);
            bars[0].y = bars[1].y = (float)((display->bars[1].corners[0].y >> 3) - 3856);
            bars[2].y = bars[3].y = (float)((display->bars[1].corners[1].y >> 3) - 3856) + 16;
            SET_DEPTH(bars, .11111108f);
            SET_COLOR(bars, 0xff000000);
            drawQueue.screenQuad(bars);
        }
        drawLoadingHints(display->alpha, display->hintTime);
        display->hintTime += 4;
    } else {
        fullscreen = spriteBuffer;
        fullscreen->flags = EnableBlend | FixedUV;
        fullscreen->corners[0].x = 1728 << 4;
        fullscreen->corners[1].x = (1728 + 640) << 4;
        fullscreen->corners[0].y = 1936 << 4;
        fullscreen->corners[1].y = (1936 + 224) << 4;
        fullscreen->corners[0].z = 0xf00000;
        fullscreen->uv[0].u = 8;
        fullscreen->uv[1].u = (640 << 4) + 8;
        fullscreen->uv[0].v = 8;
        fullscreen->uv[1].v = (448 << 4) + 8;
        prepareSprite(fullscreen, 2);
        if (display->phase < 10)
            fullscreen->rgba = ((unsigned)(truncateFloat(display->alpha * 128) & 255) << 24) | 0x808080;
        else
            fullscreen->rgba = 0x80808080;
        fullscreen->flags = EnableBlend | FixedUV;
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = packetStatePair(packetCursor, 1, 1);
        packetCursor = setPacketTexture(packetCursor, 19);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        if (currentStage >= 20 && currentStage <= 25) {
            packetCursor = submitSprite(packetCursor, fullscreen);
        } else {
            box = (RectPacket *)spriteBuffer;
            box->flags = 0;
            box->corners[0].x = 1728 << 4;
            box->corners[1].x = (1728 + 640) << 4;
            box->corners[0].y = 1936 << 4;
            box->corners[1].y = (1936 + 240) << 4;
            box->corners[0].z = 0xffff00;
            box->rgba = 0x80000000;
            packetCursor = submitRectangle(packetCursor, box);
        }
        packetCursor = packetState(packetCursor, 0);
        pulseMenuIndicator(421, 135, 0, 0);
        display->labelWidth = 256;
    }
    ++display->age;
}
