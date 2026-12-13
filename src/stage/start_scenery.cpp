#include "camera_data.h"
#include "cut_effects.h"
#include "fixed_flames.h"
#include "flying_effects.h"
#include "legacy_files.h"
#include "linkage.h"
#include "mission_event.h"
#include "player_camera.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_moon.h"
#include "stage_scenery.h"

extern Vec4 stage3Ambient3, stage6Ambient3, stage7Ambient3;

struct ScreenPlacement {
    int offset;
    Vec4 position;
};

DATA_SECTION ScreenPlacement stage3Screens[] = {
    {343840, {15694, -490, -2701, 1}}, {341600, {15594, -490, -2699, 1}},
    {349648, {15493, -490, -2699, 1}}, {346864, {15195, -490, -2699, 1}},
    {333024, {15095, -490, -2701, 1}}, {330480, {14995, -490, -2699, 1}},
    {328064, {14907, -490, -2700, 1}}
};
DATA_SECTION Vec4 stage3Transom = {15256, -710, -2700, 1};
DATA_SECTION Vec4 stage6MoonOffset = {-2500, -1500, -2500, 1};
DATA_SECTION int stage6PropFile = 363;
DATA_SECTION SceneryPlacement stage6Prop = {4992, {7197, -2676, -3900, 1}, 64};
DATA_SECTION int stage7ZoneState[16] = {};

void createStage3Lamps();
void createStage3Splash();
void createStage3Props();
void createStage3Npc();
void createSlidingScreen(const Vec4 *position, int offset);
void createTransom(const Vec4 *position);
void createStage3Dust();
void createStage6Lamps();
void createStage6Fire();
void createStage7Actors();
void createStage7Traps();
void createStage7Gears();
void createStage7LargeGear();

int startStage3()
{
    int i;
    EventDoor *door;
    Moon *disc;
    setAmbientColor(3, &stage3Ambient3);
    startEvents();
    startStage3Cuts();
    createStage3Lamps();
    createStage3Splash();
    if (stageLayout == 2) {
        createStage3Props();
        createStage3Npc();
    }
    door = (EventDoor *)createTask(updateEventDoor, 7000, sizeof(EventDoor), "EVEDR");
    if (door) {
        door->phase = 0;
        door->alternate = updateEventDoor;
        door->group = 17;
    }
    createMoths();
    for (i = 0; i < 7; ++i)
        createSlidingScreen(&stage3Screens[i].position, stage3Screens[i].offset);
    createTransom(&stage3Transom);
    disc = (Moon *)createTask(updateStage3Moon, 20000, sizeof(Moon), "MOON");
    if (disc) {
        moonActive = 1;
        disc->phase = 0;
        disc->alternate = updateStage3Moon;
        disc->group = 17;
    }
    setupCandles(24, 5);
    clearFlameLights();
    reserveFlameContacts(26);
    setupFlames(0, 2, 0, 1, 0x105);
    setupFlames(1, 24, 1, 0, 0x104);
    startFlameContacts();
    placeStage3Flames();
    createBackgroundTask(stage3Background);
    createStage3Dust();
    return 1;
}

int startStage6()
{
    stageView = 1;
    cameraZone = 0;
    stageViewMode = 0;
    setAmbientColor(3, &stage6Ambient3);
    clearFlameLights();
    reserveFlameContacts(26);
    setupFlames(0, 24, 0, 1, 0x101);
    setupFlames(1, 2, 0, 1, 0x115);
    startFlameContacts();
    setupCandles(16, 1);
    createStage6Lamps();
    placeStage6Flames();
    startEvents();
    createStage6Fire();
    createAreaMoon(&stage6MoonOffset, 25, -1);
    startStage6Cuts();
    createBackgroundTask(stage6Background);
    if (stageLayout)
        missionFlags |= 2;
    if (stageLayout == 2)
        createSceneryProp(&stage6Prop, legacyFiles[stage6PropFile]);
    return 1;
}

int startStage7()
{
    for (int i = 0; i < 16; ++i)
        stage7ZoneState[i] = 0;
    setAmbientColor(3, &stage7Ambient3);
    createStage7Actors();
    createStage7Traps();
    createStage7Gears();
    startEvents();
    startStage7Cuts();
    setupCandles(32, 5);
    clearFlameLights();
    setupFlames(0, 24, 1, 0, 0x104);
    setupFlames(1, 16, 1, 0, 0x144);
    placeStage7Flames();
    createBackgroundTask(stage7Background);
    if (stageLayout == 1)
        createStage7LargeGear();
    stageView = 0;
    return 1;
}
