#include "audio.h"
#include "linkage.h"
#include "packet_api.h"
#include "pause.h"
#include "screen.h"
#include "stage.h"

DATA_SECTION int pauseStep = 0;
DATA_SECTION int pauseWindowReady = 0;
DATA_SECTION int pauseSelection = 0;
DATA_SECTION MessageWindow *pauseWindow = 0;
DATA_SECTION int pauseMenuActive = 0;

struct PauseCursor { short x, y; };
DATA_SECTION SpriteLayout pauseOptions[3] = {
    {64, 318, 0x04ffffff, 0, 96, 512, 32, 14, 0x80808080, EnableBlend},
    {64, 350, 0x04ffffff, 0, 128, 512, 32, 14, 0x80808080, EnableBlend},
    {64, 382, 0x04ffffff, 0, 160, 512, 32, 14, 0x80808080, EnableBlend}
};
DATA_SECTION SpriteLayout stage28Option =
    {64, 350, 0x04ffffff, 0, 0, 512, 32, 49, 0x80808080, EnableBlend};
DATA_SECTION SpriteLayout pauseMarker =
    {227, 314, 0x04ffffff, 0, 64, 67, 28, 14, 0x80808080, EnableBlend};
DATA_SECTION PauseCursor pausePositions[3] = {{227, 314}, {115, 346}, {216, 378}};
DATA_SECTION PauseCursor stage28Position = {127, 346};

void openPauseMenu()
{
    if (gameFlags & SplitScreen)
        return;
    if (currentStage == 26)
        return;
    pauseMenuActive = 1;
    pauseSelection = 2;
    pauseStep = 0;
    pauseWindowReady = 0;
}

void closePauseMenu()
{
    pauseMenuActive = 0;
    pauseSelection = 2;
    pauseStep = 0;
    pauseWindowReady = 0;
}

void updatePauseMenu()
{
    Actor *player;
    SpritePacket row;
    int option;
    SpritePacket *face;
    short entries;
    if (!pauseMenuActive)
        return;
    if (inputCodes & FirstSkillMenu)
        return;
    entries = 3;
    switch (pauseStep) {
    case 0:
        if (menuButtons[0] & Up) {
            if (currentStage == 17) {
                pauseSelection = (pauseSelection + entries - 1) % entries;
                if (pauseSelection == 1)
                    pauseSelection = (pauseSelection + entries - 1) % entries;
            } else {
                pauseSelection = (pauseSelection + entries - 1) % entries;
            }
            playChannelEffect(38, 1, MaxVolume, MaxVolume);
        } else if (menuButtons[0] & Down) {
            if (currentStage == 17) {
                pauseSelection = (pauseSelection + entries + 1) % entries;
                if (pauseSelection == 1)
                    pauseSelection = (pauseSelection + entries + 1) % entries;
            } else {
                pauseSelection = (pauseSelection + entries + 1) % entries;
            }
            playChannelEffect(38, 1, MaxVolume, MaxVolume);
        }

        if (pressedButtons[0] & confirmButton) {
            playChannelEffect(39, 2, MaxVolume, MaxVolume);
            switch (pauseSelection) {
            case 0:
            case 1: {
                WindowLayout layout;
                layout.type = 0;
                layout.x = 48;
                layout.y = 318;
                layout.width = 544;
                layout.height = 112;
                layout.depth = 0x04ffffff;
                pauseWindowReady = 0;
                pauseWindow = openMessageWindow<PausePrompt>(&layout, &pauseWindowReady);
                ++pauseStep;
                break;
            }
            case 2:
                pressedButtons[0] |= Start;
                recentStickButtons[0] &= ~confirmButton;
                for (option = 0; option < 6; ++option)
                    stickHistory[0][option] = 0;
            }
        }
        break;
    case 1:
        if (pauseWindowReady)
            ++pauseStep;
        break;
    case 2:
        if (pressedButtons[0] & confirmButton) {
            playChannelEffect(39, 2, MaxVolume, MaxVolume);
            pauseWindowReady = 0;
            closeMessageWindow(pauseWindow);
            pauseStep = 4;
        } else if (pressedButtons[0] & cancelButton) {
            pauseWindowReady = 0;
            closeMessageWindow(pauseWindow);
            pauseStep = 3;
        }
        break;
    case 3:
        if (pauseWindowReady)
            pauseStep = 0;
        break;
    case 4:
        if (pauseWindowReady) {
            player = playerActors[0];
            switch (pauseSelection) {
            case 0:
                player->requests |= 0x101;
                break;
            case 1:
                player->requests |= 0x201;
            }
            pressedButtons[0] |= Start;
        }
    }
    packetCursor = resetPacketBlend(packetCursor);
    for (option = 0; option < entries; ++option) {
        if (currentStage == 28 && option == 1)
            buildSprite(&row, &stage28Option);
        else
            buildSprite(&row, &pauseOptions[option]);
        prepareSprite(&row, 2);
        face = &row;
        if (currentStage == 17)
            face->rgba = pauseSelection == option ? 0x80808080 : (option == 1 ? 0x20202020 : 0x40808080);
        else
            face->rgba = pauseSelection == option ? 0x80808080 : 0x40808080;
        packetCursor = setPacketTexture(packetCursor, face->texture);
        packetCursor = submitSprite(packetCursor, face);
    }

    buildSprite(&row, &pauseMarker);
#define PLACE_MARKER(point)                                      \
    row.corners[0].x = ((point).x + 1728) << 4;                  \
    row.corners[1].x = row.corners[0].x + (67 << 4);              \
    row.corners[0].y = (((point).y >> 1) + 1936) << 4;           \
    row.corners[1].y = row.corners[0].y + (14 << 4)
    if (currentStage == 28 && pauseSelection == 1) {
        PLACE_MARKER(stage28Position);
    } else {
        PLACE_MARKER(pausePositions[pauseSelection]);
    }
#undef PLACE_MARKER
    prepareSprite(&row, 2);
    face = &row;
    packetCursor = setPacketTexture(packetCursor, face->texture);
    packetCursor = submitSprite(packetCursor, face);
    packetCursor = packetState(packetCursor, 0);
}
