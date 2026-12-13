#include "application.h"
#include "draw_queue.h"
#include "linkage.h"
#include "projection.h"
#include "screen.h"
#include "view.h"

extern int modelPacketBank;
DATA_SECTION int initialPacketBank = 0;
DATA_SECTION unsigned screenEffects = 0;
DATA_SECTION unsigned frameBlend = 0;
DATA_SECTION short initialAlpha = 0;
DATA_SECTION short initialShade = 0;

void initializeDrawing()
{
    modelPacketBank = initialPacketBank = 0;
    screenEffects = 0;
    frameBlend = 64;
    initialAlpha = 64;
    initialShade = 32;
    identityMatrix(&identity);
    clipMin.x = 0x5300;
    clipMin.y = 0x5ee0;
    clipMin.z = 0;
    clipMin.w = 1;
    clipMax.x = 0xad00;
    clipMax.y = 0xa120;
    clipMax.z = 0;
    clipMax.w = 0x489c4000;
}

void DrawQueue::initialize()
{
}
