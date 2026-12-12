#include "controller.h"
#include "dialog.h"
#include "draw_queue.h"
#include "linkage.h"
#include "packet_api.h"
#include "screen.h"
#include "stage.h"

extern const unsigned char warningDDS[0x20080];
extern void *graphicsDevice;
extern SpritePacket *spriteBuffer;

DATA_SECTION DialogBox warningBox = {};
DATA_SECTION Texture *warningTexture = 0;
DATA_SECTION int activeWarning = NoWarning;

DATA_SECTION SpriteLayout warningLayouts[10] = {
    {48, 176, 0x8ffffff, 0, 0, 544, 128, ErrorTexture, 0x80808080, EnableBlend},
    {64, 192, 0x8ffffff, 0, 0, 512, 64, ErrorTexture, 0x80808080, EnableBlend},
    {128, 192, 0x8ffffff, 64, 64, 384, 24, ErrorTexture, 0x80808080, EnableBlend},
    {128, 192, 0x8ffffff, 64, 88, 384, 24, ErrorTexture, 0x80808080, EnableBlend},
    {128, 192, 0x8ffffff, 64, 112, 384, 24, ErrorTexture, 0x80808080, EnableBlend},
    {128, 192, 0x8ffffff, 64, 136, 384, 24, ErrorTexture, 0x80808080, EnableBlend},
    {64, 192, 0x8ffffff, 0, 160, 512, 24, ErrorTexture, 0x80808080, EnableBlend},
    {64, 192, 0x8ffffff, 0, 184, 512, 24, ErrorTexture, 0x80808080, EnableBlend},
    {64, 192, 0x8ffffff, 0, 208, 512, 24, ErrorTexture, 0x80808080, EnableBlend},
    {64, 192, 0x8ffffff, 0, 232, 512, 24, ErrorTexture, 0x80808080, EnableBlend},
};

void initWarningTexture()
{
    D3DXCreateTextureFromFileInMemoryEx(graphicsDevice, warningDDS, sizeof(warningDDS),
                                       -1, -1, 1, 0, -1, 1, -1, -1, 0, 0, 0, &warningTexture);
    drawQueue.setTexture(ErrorTexture, warningTexture, 512, 256);
}

void setWarning(int warning)
{
    if (warning == activeWarning)
        return;
    activeWarning = warning;
    openDialog(&warningBox, warningLayouts, 0x8fffffd, 10);
}

#define HIDE_CONTROLLER_WARNING()                                                  \
    ((!(missionFlags & 1) && gameplaySuspended() && !forceControllerCheck) ||        \
     ((missionFlags & 1) && !forceControllerCheck) || (controllerFlags & 1) ||       \
     ((gameFlags & 0x01000000) && !forceControllerCheck))

#define CONNECTED(player) (controllerPorts[playerPort[player]].handle)
#define MESSAGE(player) warningLayouts[playerPort[player] + base]

void drawWarning()
{
    SpritePacket *draw;
    int base, row;
    switch (activeWarning) {
    case DiscWarning:
        if (drawDialog(&warningBox)) {
            draw = spriteBuffer;
            buildSprite(draw, &warningLayouts[1]);
            setPacketTexture(0, warningLayouts[1].texture);
            submitSprite(packetCursor, draw);
        }
        break;
    case ControllerWarning:
        if (getGameMode() == 3 && !onlineSessionActive())
            base = 6;
        else
            base = 2;
        if (forceControllerCheck)
            base = 2;

        if (((!onlineSessionActive() && (gameFlags & SplitScreen)) || checkBothPads) &&
            playerPort[1] != UnassignedPort) {
            if (drawDialog(&warningBox)) {
                if (CONNECTED(0) && CONNECTED(1)) {
                    activeWarning = NoWarning;
                    break;
                }
                if (HIDE_CONTROLLER_WARNING()) {
                    activeWarning = NoWarning;
                    break;
                }
                row = 192;
                if (!CONNECTED(0)) {
                    draw = spriteBuffer;
                    buildSprite(draw, &MESSAGE(0));
                    setPacketTexture(0, MESSAGE(0).texture);
                    submitSprite(0, draw);
                    row += 40;
                }
                if (playerPort[1] != UnassignedPort && !CONNECTED(1)) {
                    draw = spriteBuffer;
                    buildSprite(draw, &MESSAGE(1));
                    draw->corners[0].y = ((row >> 1) + 1936) << 4;
                    draw->corners[1].y = ((MESSAGE(1).height >> 1) << 4) + draw->corners[0].y;
                    setPacketTexture(0, MESSAGE(1).texture);
                    submitSprite(0, draw);
                }
            }
        } else {
            // This path checks the handle before testing for an unassigned port.
            if (CONNECTED(0)) {
                activeWarning = NoWarning;
                break;
            }
            if (HIDE_CONTROLLER_WARNING()) {
                activeWarning = NoWarning;
                break;
            }
            if (playerPort[0] == UnassignedPort) {
                activeWarning = NoWarning;
                break;
            }
            if (drawDialog(&warningBox)) {
                draw = spriteBuffer;
                buildSprite(draw, &MESSAGE(0));
                setPacketTexture(0, MESSAGE(0).texture);
                submitSprite(0, draw);
            }
            if (!onlineSessionActive())
                leftMotor[0] = rightMotor[0] = 0;
        }
    }
}
