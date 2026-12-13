#include "crystal.h"
#include "cut_actions.h"
#include "foliage.h"
#include "lava.h"
#include "stage_resources.h"

Wind *startStageWind(int stage)
{
    Wind *ambient = 0;
    Vec4 offset;
    switch (stage) {
    case 0:
        ambient = startWind(1, 0.1f, 3000);
        break;
    case 1:
        ambient = startWind(0.5f, 0, 300);
        break;
    case 2:
        ambient = startWind(0.5f, 0.4f, 60);
        break;
    case 3:
        ambient = startWind(1, 0.4f, 3000);
        startCherryPetals();
        break;
    case 4:
        ambient = startWind(0.5f, 0.4f, 60);
        startGlisten();
        startWaterDrops();
        startCrystalWind();
        if (!stageLayout) {
            offset.x = 11363.3f;
            offset.y = -4087.7f;
            offset.z = -6787.8f;
            offset.w = 1;
            createPortal(&offset, 0);
        }
        break;
    case 5: case 11:
        ambient = startWind(0.3f, 0, 300);
        break;
    case 6:
        ambient = startWind(0.4f, 1, 300);
        startMapleLeaves();
        startStage6Wind();
        break;
    case 7:
        ambient = startWind(0.3f, 0, 300);
        startLavaDoors();
        break;
    case 8:
        ambient = startWind(1, 0, 60);
        break;
    case 17:
        ambient = startWind(0.5f, 0.4f, 60);
        if (!stageLayout) {
            offset.x = 3750;
            offset.y = -650;
            offset.z = -8890;
            offset.w = 1;
            createPortal(&offset, 1.5707964f);
        }
        break;
    default:
        ambient = startWind(0.5f, 0.4f, 60);
    }
    stageWind = ambient;
    return stageWind;
}
