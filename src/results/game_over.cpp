#include "game_over.h"
#include "environment.h"
#include "loadout.h"
#include "packet_api.h"
#include "results.h"

struct GameOverMessage : Task {
    int step, character, delay;
    unsigned char *finished;
    int alpha;
    SpritePacket sprites[7];
};

void updateGameOverMessage(void *data);
void finishPackets(PacketCursor *cursor);

Task *showGameOverMessage(int character, int delay, unsigned char *finished)
{
    GameOverMessage *message = (GameOverMessage *)
        createTask(updateGameOverMessage, 144, sizeof(GameOverMessage), "GOMes");
    message->step = 0;
    message->character = character;
    message->delay = delay;
    message->finished = finished;
    return message;
}

void updateGameOverMessage(void *data)
{
    GameOverMessage *display = (GameOverMessage *)data;
    unsigned rgba;
    int part;
    SpritePacket *panel;
    if (*display->finished) {
        destroyTask(display);
        return;
    }
    switch (display->step) {
    case 0:
        for (part = 0; part < 7; ++part) {
            panel = &display->sprites[part];
            if (gameLanguage == Japanese)
                buildSprite(panel, &gameOverLayouts[VerticalText][display->character][part]);
            else
                buildSprite(panel, &gameOverLayouts[HorizontalText][display->character][part]);
            prepareSprite(panel, 2);
        }
        display->alpha = 0;
        ++display->step;
        // fall through
    case 1:
        --display->delay;
        if (display->delay < 0)
            ++display->step;
        break;
    case 2:
        ++display->alpha;
        if (display->alpha >= 128)
            ++display->step;
        break;
    }

    rgba = (display->alpha << 24) | 0x808080;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketBlend(packetCursor, 0x44);
    packetCursor = setPacketTexture(packetCursor, 46);
    packetCursor = passPacket(packetCursor, (unsigned)display->sprites);
    for (part = 0; part < 6; ++part) {
        panel = &display->sprites[part];
        panel->rgba = rgba;
        packetCursor = submitSprite(packetCursor, panel);
    }
    // The bottom strip keeps its own opacity throughout the fade.
    packetCursor = submitSprite(packetCursor, &display->sprites[6]);
    finishPackets(packetCursor);
    packetCursor = packetState(packetCursor, 0);
}

Task *startGameOver(int *result)
{
    MissionStats *player = &missionStats[0];
    Task *next;
    int hero = player->character;
    storeEquipment(0);
    saveInventory(0);
    switch (hero) {
    default:
        setEnvironment(100);
        next = startRikimaruScene(result);
        break;
    case Ayame:
        setEnvironment(101);
        next = startAyameScene(result);
        break;
    case Tesshu:
        setEnvironment(102);
        next = startTesshuScene(result);
        break;
    }
    return next;
}
