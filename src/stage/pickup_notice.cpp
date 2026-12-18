#include "hud_frames.h"
#include "controller.h"
#include "debug_text.h"
#include "draw_queue.h"
#include "screen.h"
#include "settings.h"

extern "C" unsigned strlen(const char *text);

#define LOCAL_PICKUP() \
    ((!display->player && isSessionHost()) || (display->player == 1 && !isSessionHost()))

#define PICKUP_BANNER(depth) \
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent); \
    v[0].x = v[2].x = (float)left; \
    v[1].x = v[3].x = left + 256.0f; \
    v[0].y = v[1].y = (float)y; \
    v[2].y = v[3].y = y + 32.0f; \
    v[0].z = v[1].z = v[2].z = v[3].z = depth; \
    v[0].u = v[2].u = 1.0f / 512; \
    v[1].u = v[3].u = 511.0f / 512; \
    v[0].v = v[1].v = 321.0f / 512; \
    v[2].v = v[3].v = 383.0f / 512; \
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80808080; \
    packetCursor = setPacketTexture(packetCursor, 1); \
    drawQueue.screenSprite(v)

void updatePickupNotice(ItemDisplay *display)
{
    TexturedPoint v[4];
    int y, left;
    if (display->bag->pickupTimer > 0) {
        --display->bag->pickupTimer;
        if (!display->bag->pickupStatus) {
            if (isSessionConnected()) {
                if (LOCAL_PICKUP()) {
                    left = 359;
                    y = 348;
                }
            } else if (gameFlags & SplitScreen) {
                if (display->player) {
                    left = 354;
                    y = 88;
                } else {
                    left = 34;
                    y = 88;
                }
            } else {
                left = 359;
                y = 348;
            }
            PICKUP_BANNER(0.111111104f);
        } else {
            SpritePacket label;
            int width;
            const char *message;
            const char *strings[] = {
                "Box of Explosives", "Caisse d'explosifs", "Caja de Explosivos",
                "Scatola di esplosivi", "Sprengsatz-Schachtel"
            };
            switch (releaseLanguage) {
            default:
                left = 500;
                y = 169;
                packetCursor = resetPacketBlend(packetCursor);
                packetCursor = clearPacketTexture(packetCursor);
                packetCursor = packetStatePair(packetCursor, 0, 1);
                packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
                label.corners[0].x = (left + 0x6c0) << 4;
                label.corners[1].x = (left + 64 + 0x6c0) << 4;
                label.corners[0].y = (y + 0x790) << 4;
                label.corners[1].y = (y + 16 + 0x790) << 4;
                prepareSprite(&display->sprite, 2);
                label.uv[0].u = 0x400;
                label.uv[0].v = 0xa00;
                label.uv[1].u = 0x7f0;
                label.uv[1].v = 0xbf0;
                label.rgba = 0x80808080;
                packetCursor = setPacketTexture(packetCursor, 3);
                packetCursor = submitSprite(packetCursor, &label);
                packetCursor = packetStatePair(packetCursor, 1, 1);
                packetCursor = packetState(packetCursor, 1);
                return;
            case English: case 6: case 7:
                message = strings[0];
                break;
            case French:
                message = strings[1];
                break;
            case Spanish:
                message = strings[2];
                break;
            case Italian:
                message = strings[3];
                break;
            case German:
                message = strings[4];
                break;
            }
            width = strlen(message);
            if (isSessionConnected()) {
                if (LOCAL_PICKUP()) {
                    left = 600 - width * 10;
                    y = 173;
                }
            } else if (gameFlags & SplitScreen) {
                if (display->player) {
                    left = 339;
                    y = 24;
                } else {
                    left = 19;
                    y = 24;
                }
            } else {
                left = 600 - width * 10;
                y = 173;
            }
            drawColoredText(left, y, message, 4, 0x80808080);
        }
    }
}

void drawRecordedPickup(ItemDisplay *display)
{
    TexturedPoint v[4];
    int y, left;
    if (LOCAL_PICKUP()) {
        left = 359;
        y = 348;
    }
    PICKUP_BANNER(1.0f);
}
