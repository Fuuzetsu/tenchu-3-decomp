#include "audio.h"
#include "controller.h"
#include "fade.h"
#include "linkage.h"
#include "multiplayer_menu.h"
#include "packet_api.h"
#include "texture_cache.h"
#include "view.h"
#include "wind.h"

DATA_SECTION DialogBox padDialog = {};
DATA_SECTION int padDialogOpen = 0;

MultiplayerMenu *openMultiplayerMenu(unsigned *result)
{
    MultiplayerMenu *menu = (MultiplayerMenu *)createTask(loadMultiplayerMenu, 25000, sizeof(MultiplayerMenu), "MSel");
    menu->versus = (unsigned char)*result;
    *result = 0;
    menu->result = result;
    menu->phase = 0;
    return menu;
}

void loadMultiplayerMenu(void *data)
{
    MultiplayerMenu *current = (MultiplayerMenu *)data;
    MultiplayerBackdrop *back;
    switch (current->phase) {
    case 0:
        padDialogOpen = 0;
        ++current->phase;
    case 1:
        finishFade(ToBlack);
        ++current->phase;
    case 2:
        textureCache.loadGroup("multi_back_E.con", -1);
        textureCache.loadGroup("multi_chara_E.con", -1);
        textureCache.loadGroup("multi_mission_E.con", -1);
        startWind(.1f, 0, 3000);
        current->flames[1] = 0;
        current->flames[0] = 0;
        current->smoke = startMenuSmoke(0xff200);
        back = (MultiplayerBackdrop *)createTask(drawMultiplayerBackdrop, 15000, sizeof(MultiplayerBackdrop), "Scren");
        buildSprite(&back->sprite, &multiplayerBackdrop);
        prepareSprite(&back->sprite, 2);
        back->menu = current;
        back->result = current->result;
        primaryCamera->eye.x = 0;
        primaryCamera->eye.y = -134.22202f;
        primaryCamera->eye.z = -230.57549f;
        primaryCamera->eye.w = 1;
        primaryCamera->target.x = 0;
        primaryCamera->target.y = -155.20221f;
        primaryCamera->target.z = -.073035002f;
        primaryCamera->target.w = 1;
        primaryCamera->focalLength = 800;
        gameFlags &= ~0x4000000;
        checkBothPads = 1;
        ++current->phase;
    case 3:
        if (!playMusic(10))
            break;
        current->phase = 0;
        if (current->versus)
            current->update = selectVersusRoster;
        else
            current->update = selectCoopRoster;
        gameFlags &= ~0x1800000;
        break;
    }
}

void drawMultiplayerBackdrop(void *data)
{
    MultiplayerBackdrop *back = (MultiplayerBackdrop *)data;
    if (*back->result) {
        destroyTask(back);
        return;
    }
    uploadResultPage(back->menu->legacySlots[back->sprite.texture], 0);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, back->sprite.texture);
    packetCursor = submitSprite(packetCursor, &back->sprite);
    packetCursor = packetState(packetCursor, 0);
}

void dropRosterPanel(void *data)
{
    FallingPanel *current = (FallingPanel *)data;
    SpritePacket *draw = spriteBuffer;
    switch (current->phase) {
    case 0:
        if (--current->delay < 0)
            ++current->phase;
        break;
    case 1:
        current->sprite.corners[0].y += (current->speed >> 1) << 4;
        current->sprite.corners[1].y = current->sprite.corners[0].y + current->sprite.height;
        current->sprite.height -= 24;
        if (current->sprite.height < 0)
            current->sprite.height = 0;
        if (current->sprite.corners[0].y > (2192 << 4))
            destroyTask(current);
        break;
    }
    *draw = current->sprite;
    prepareSprite(draw, 2);
    uploadResultPage(current->menu->legacySlots[draw->texture], 0);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, draw->texture);
    packetCursor = submitSprite(packetCursor, draw);
    packetCursor = packetState(packetCursor, 0);
}
