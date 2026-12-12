#include "environment.h"
#include "screen.h"
#include "view.h"

void setEnvironment(int stage)
{
    stageValue674 = 0;
    projectionDepthMax = 230000000.0f;
    stageValue1d8 = 0;
    screenEffects &= ~BlendModeMask;
    frameBlend = 0;
    cameras[2].farMargin = -1.0f;
    cameras[2].nearMargin = -1.0f;

    switch (stage) {
    default:
        setFog(7000, 10000, 0, 4, 8, 0, 1.0f);
        break;
    case 0:
    case 16:
    case 28:
        setFog(2500, 8000, 16, 29, 30, 0, 1.0f);
        projectionDepthMax = 64000000.0f;
        stageValue1d8 = 56;
        break;
    case 1:
        setFog(600, 5000, 28, 30, 29, 0, 0.78f);
        stageValue674 = 16;
        projectionDepthMax = 64000000.0f;
        stageValue1d8 = 48;
        break;
    case 2:
        setFog(3000, 7000, 16, 28, 31, 0, 1.0f);
        stageValue674 = 16;
        projectionDepthMax = 108000000.0f;
        stageValue1d8 = 64;
        break;
    case 3:
        setFog(4000, 5000, 31, 30, 32, 0, 1.0f);
        projectionDepthMax = 150000000.0f;
        stageValue1d8 = 80;
        break;
    case 4:
        setFog(3000, 5000, 24, 30, 29, 0, 1.0f);
        projectionDepthMax = 80000000.0f;
        stageValue1d8 = 72;
        break;
    case 5:
        setFog(5000, 7500, 28, 28, 28, 0, 1.0f);
        projectionDepthMax = 128000000.0f;
        break;
    case 6:
        setFog(500, 15000, 35, 40, 37, 0, 0.7f);
        stageValue674 = 16;
        projectionDepthMax = 200000000.0f;
        stageValue1d8 = 38;
        break;
    case 7:
        setFog(3000, 7000, 25, 28, 32, 0, 1.0f);
        projectionDepthMax = 45000000.0f;
        stageValue1d8 = 64;
        break;
    case 8:
    case 9:
        setFog(3000, 7000, 0, 0, 0, 0, 1.0f);
        projectionDepthMax = 64000000.0f;
        stageValue1d8 = 64;
        break;
    case 10:
    case 11:
    case 20:
    case 21:
        setFog(3000, 5000, 20, 24, 24, 0, 1.0f);
        projectionDepthMax = 128000000.0f;
        stageValue1d8 = 80;
        break;
    case 12:
    case 22:
        setFog(3000, 5000, 16, 16, 18, 0, 1.0f);
        projectionDepthMax = 270000000.0f;
        stageValue1d8 = 20;
        break;
    case 13:
    case 23:
        setFog(0, 12000, 9, 19, 25, 0, 1.0f);
        projectionDepthMax = 100000000.0f;
        stageValue1d8 = 60;
        break;
    case 14:
    case 24:
        setFog(0, 6000, 132, 105, 87, 0, 1.0f);
        projectionDepthMax = 109000000.0f;
        stageValue1d8 = 78;
        break;
    case 15:
    case 25:
        setFog(0, 10000, 16, 16, 19, 0, 1.0f);
        projectionDepthMax = 120000000.0f;
        stageValue1d8 = 50;
        break;
    case 17:
        setFog(0, 10000, 16, 18, 32, 0, 1.0f);
        projectionDepthMax = 200000000.0f;
        stageValue1d8 = 0;
        break;
    case 150:
        setFog(0, 20000, 0, 0, 0, 0, 1.0f);
        cameras[2].farMargin = -1.0f;
        cameras[2].nearMargin = -1.0f;
        projectionDepthMax = 230000000.0f;
        stageValue1d8 = 0;
        break;
    case 26:
    case 151:
        setFog(500, 9000, 72, 58, 67, 0, 1.0f);
        cameras[2].farMargin = 400.0f;
        cameras[2].nearMargin = -1.0f;
        projectionDepthMax = 90000000.0f;
        stageValue1d8 = 110;
        break;
    case 152:
        setFog(0, 50000, 72, 58, 67, 0, 1.0f);
        cameras[2].farMargin = -1.0f;
        cameras[2].nearMargin = -1.0f;
        projectionDepthMax = 1000000000.0f;
        stageValue1d8 = 90;
        break;
    case 100:
        setFog(0, 2800, 0, 0, 0, 0, 1.0f);
        cameras[2].farMargin = 10.0f;
        cameras[2].nearMargin = 60.0f;
        screenEffects = (screenEffects & ~BlendModeMask) | BlendPreviousFrame;
        frameBlend = 72;
        break;
    case 101:
        setFog(0, 2800, 0, 0, 0, 0, 1.0f);
        cameras[2].farMargin = 1600.0f;
        cameras[2].nearMargin = 1200.0f;
        screenEffects = (screenEffects & ~BlendModeMask) | BlendPreviousFrame;
        frameBlend = 72;
        break;
    case 102:
        setFog(9000, 15000, 0, 0, 0, 0, 1.0f);
        cameras[2].farMargin = 0.1f;
        cameras[2].nearMargin = 0.6f;
        screenEffects = (screenEffects & ~BlendModeMask) | BlendPreviousFrame;
        frameBlend = 72;
        projectionDepthMax = 600000000.0f;
        stageValue1d8 = 32;
        break;
    case 200:
        setFog(4000, 5000, 0, 0, 0, 0, 1.0f);
        projectionDepthMax = 10000000.0f;
        screenEffects |= FogOverride;
        break;
    case 201:
        setFog(4000, 5000, 0, 0, 0, 0, 1.0f);
        projectionDepthMax = 600000000.0f;
        screenEffects |= FogOverride;
        break;
    case 250:
        setFog(9000, 15000, 42, 46, 47, 0, 1.0f);
        screenEffects = (screenEffects & ~BlendModeMask) | BlendPreviousFrame;
        frameBlend = 0;
        projectionDepthMax = 41000000.0f;
        stageValue1d8 = 37;
        break;
    }
}
