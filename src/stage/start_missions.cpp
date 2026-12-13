#include "camera_data.h"
#include "cut_effects.h"
#include "fixed_flames.h"
#include "linkage.h"
#include "mission_event.h"
#include "player_camera.h"
#include "stage.h"
#include "stage30.h"
#include "stage_control.h"

extern Vec4 stage2Ambient3, stage17Ambient3, stage26Ambient3, stage29Ambient3, stage30Ambient3;
DATA_SECTION Vec4 stage2MoonOffset = {-4894, -2105, -1769, 1};

void createStage2Doors();
void createStage2Props();
void createStage2Boss();
void createStage8Fence();
void createStage17Effect();
void createStage26Grass();
void createStage26River();
void createStage29Lamps();
void createStage30Particles();

int startStage2()
{
    setAmbientColor(3, &stage2Ambient3);
    startEvents();
    stageMeshReserve = 0x200000;
    stageView = 1;
    clearFlameLights();
    setupFlames(1, 24, 1, 0, 0x104);
    fixedFlameCounts[0] = 17;
    createCandles(stage2Candles0, 0, &fixedFlameCounts[0], 17, 0x15);
    fixedFlameCounts[1] = 6;
    createCandles(stage2Candles1, 0, &fixedFlameCounts[1], 6, 0x15);
    fixedFlameCounts[2] = 8;
    createCandles(stage2Candles2, 0, &fixedFlameCounts[2], 8, 0x15);
    createStage2Doors();
    if (!stageLayout) {
        createAreaMoon(&stage2MoonOffset, 25, -1);
        createStage2Boss();
    }
    createStage2Props();
    startStage2Cuts();
    return 1;
}

int startStage8()
{
    if (stageLayout != 2)
        startEvents();
    startStage8Cuts();
    placeStage8Flames();
    createStage8Fence();
    clearFlameLights();
    reserveFlameContacts(4);
    setupFlames(0, 4, 0, 1, 0x101);
    startFlameContacts();
    return 1;
}

int startStage9()
{
    if (stageLayout != 2)
        startEvents();
    startStage9Cuts();
    placeStage9Flames();
    clearFlameLights();
    setupFlames(1, 8, 0, 0, 0x115);
    return 1;
}

int startStage17()
{
    setAmbientColor(3, &stage17Ambient3);
    startEvents();
    fixedFlameCounts[0] = 16;
    createCandles(stage17Candles0, 0, &fixedFlameCounts[0], 16, 0x15);
    fixedFlameCounts[1] = 4;
    createLanterns(stage17Lanterns1, 0, &fixedFlameCounts[1], 4, 4);
    fixedFlameCounts[2] = 4;
    createLanterns(stage17Lanterns2, 0, &fixedFlameCounts[2], 4, 4);
    clearFlameLights();
    reserveFlameContacts(2);
    setupFlames(0, 2, 0, 1, 0x101);
    startFlameContacts();
    createStage17Effect();
    return 1;
}

int startStage18()
{
    stageActive = 1;
    return 1;
}

int startStage26()
{
    stageView = 2;
    cameraZone = 0;
    setAmbientColor(3, &stage26Ambient3);
    createStage26Grass();
    createStage26River();
    startEvents();
    startStage26Cuts();
    clearFlameLights();
    setupFlames(1, 2, 0, 0, 0x115);
    controlLocks |= 32;
    return 1;
}

int startStage29()
{
    Moon *moon;
    setAmbientColor(3, &stage29Ambient3);
    startEvents();
    startStage29Cuts();
    createStage29Lamps();
    moon = (Moon *)createTask(updateStage29Moon, 20000, sizeof(Moon), "MOON");
    if (moon) {
        moonActive = 1;
        moon->phase = 0;
        moon->alternate = updateStage29Moon;
        moon->group = 17;
    }
    setupCandles(17, 5);
    clearFlameLights();
    reserveFlameContacts(30);
    setupFlames(0, 10, 0, 1, 0x105);
    setupFlames(1, 20, 1, 0, 0x104);
    startFlameContacts();
    placeStage29Flames();
    return 1;
}

int startStage30()
{
    Moon *moon;
    setAmbientColor(3, &stage30Ambient3);
    startEvents();
    startStage30Cuts();
    createHangingProps();
    createStage30Particles();
    moon = (Moon *)createTask(updateStage30Moon, 20000, sizeof(Moon), "MOON");
    if (moon) {
        moonActive = 1;
        moon->phase = 0;
        moon->alternate = updateStage30Moon;
        moon->group = 17;
    }
    setupCandles(11, 5);
    clearFlameLights();
    reserveFlameContacts(27);
    setupFlames(1, 9, 0, 1, 0x115);
    setupFlames(0, 18, 1, 0, 0x104);
    startFlameContacts();
    placeStage30Flames();
    return 1;
}
