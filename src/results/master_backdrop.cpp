#include "result_task.h"
#include "fade.h"
#include "packet_api.h"

extern SpritePacket *spriteBuffer;

void showMasterBackdrop(void *data)
{
    ResultBackdrop *backdrop = (ResultBackdrop *)data;
    unsigned mask;
    SpritePacket *sprite;
    TexturedPacket *quad;
    int component;

    if (*backdrop->choice) {
        destroyTask(backdrop);
        return;
    }
    switch (backdrop->phase) {
    case 0:
        sprite = backdrop->sprites;
        buildSprite(sprite, &masterBackdrop);
        prepareSprite(sprite, 2);
        backdrop->intensity = 0;
        backdrop->scroll = 0;
        ++backdrop->phase;
    case 1:
        if (backdrop->screen->skip) {
            startFade(10, FromWhite);
            backdrop->intensity = 0x800000;
            ++backdrop->phase;
            break;
        }
        backdrop->intensity += 0x6666;
        if (backdrop->intensity > 0x800000) {
            backdrop->intensity = 0x800000;
            ++backdrop->phase;
        }
        break;
    }

    component = backdrop->intensity & 0xff0000;
    mask = 0x80000000 | component | (component >> 8) | (component >> 16);
    quad = (TexturedPacket *)spriteBuffer;
    quad->position[0].x = quad->position[2].x = 1728 << 4;
    quad->position[1].x = quad->position[3].x = (1728 + 640) << 4;
    quad->position[0].y = quad->position[1].y = 1936 << 4;
    quad->position[2].y = quad->position[3].y = (1936 + 224) << 4;
    quad->position[0].z = quad->position[1].z = quad->position[2].z = quad->position[3].z = 0xff1000;
    quad->st[0].s = quad->st[2].s = backdrop->scroll;
    quad->st[1].s = quad->st[3].s = backdrop->scroll + 1.0f;
    quad->st[0].t = quad->st[1].t = 0.0f;
    quad->st[2].t = quad->st[3].t = 0.582f;
    quad->color[0].q = quad->color[1].q = quad->color[2].q = quad->color[3].q = 1.0f;
    quad->color[0].rgba = quad->color[1].rgba = quad->color[2].rgba = quad->color[3].rgba = mask;
    quad->flags = EnableBlend | SmoothShading;
    prepareResultQuad(quad, 4);
    selectResultTexture(backdrop->screen->slots[9], 0);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 69);
    packetCursor = passPacket(packetCursor, 0);
    packetCursor = submitShadedQuad(packetCursor, quad);
    packetCursor = packetState(packetCursor, 0);
    backdrop->scroll -= 0.0005f;
    if (backdrop->scroll <= 0)
        backdrop->scroll += 1.0f;

    sprite = backdrop->sprites;
    sprite->rgba = mask;
    selectResultTexture(backdrop->screen->textureWords[sprite->texture], 0);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 70);
    packetCursor = submitSprite(packetCursor, sprite);
    packetCursor = packetState(packetCursor, 0);
}
