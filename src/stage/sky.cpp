#include "linkage.h"
#include "sky.h"
#include "stage.h"
#include "stage_resources.h"
#include "view.h"

DATA_SECTION int skyIndex = -1;
DATA_SECTION int landscapeIndex = -1;
DATA_SECTION SkyDome *skyDome = 0;
DATA_SECTION int skyVariant = 0;
DATA_SECTION int skyReady = 0;
DATA_SECTION int landscapeActive = 0;
DATA_SECTION float skyOffset = 0;
DATA_SECTION float secondSkyOffset = 0;

extern Vec4 skyBounds[];
void buildSkyAlternative();

int skyMask(const Vec4 *bounds)
{
    return 0x300;
}

int insideSkyRegion(const SkyRegion *regions, const Vec4 *position)
{
    float distance;
    while (1) {
        distance = horizontalDistanceSquared((const Vec4 *)regions, position);
        if (distance < regions->radiusSquared)
            return 1;
        if (regions->end == -1)
            return 0;
        ++regions;
    }
    return 0;
}

int skyVisibility(int stage, int check)
{
    int visible, inside;
    if (gameplaySuspended())
        return 0;
    if (check) {
        visible = skyMask(skyBounds);
        if (!visible)
            return 0;
    } else {
        visible = 1;
    }
    switch (stage) {
    case 4:
        inside = insideSkyRegion(stage4SkyRegions, &primaryCamera->eye);
        if (!inside)
            visible = 0;
    }
    return visible;
}

#define BUILD_SKY() \
    switch (skyPresets[skyIndex].flags & 0xc0) { \
    case 0x80: buildSkyAlternative(); break; \
    case 0x40: buildSkyRings(); break; \
    default: buildSkyGrid(); \
    }

#define CREATE_SKY_TASK(label) \
    sky = (SkyDome *)createTask(updateSky, 50, sizeof(SkyDome), label); \
    sky->alternate = emptyTask; \
    sky->group = 17; \
    skyDome = sky; \
    sky->degrees = 0; \
    sky->offset = 0.0f; \
    sky->secondOffset = 0.0f; \
    sky->ticks = 0

void startSky()
{
    SkyDome *sky;
    int layout;
    if (!skyDome) {
        if (stageLayout < 3)
            layout = stageLayout;
        else
            layout = 0;
        skyIndex = stageSkies[layout][currentStage][skyVariant];
        if (skyIndex != -1) {
            BUILD_SKY();
        }
        CREATE_SKY_TASK("SkyDome");
    }
}

void startSkyPreset(int preset)
{
    SkyDome *sky;
    if (!skyDome) {
        skyIndex = preset;
        BUILD_SKY();
        CREATE_SKY_TASK("SkyDome2");
    }
}

void selectSky(int index)
{
    int layout;
    if (skyDome) {
        skyVariant = index;
        if (stageLayout < 3)
            layout = stageLayout;
        else
            layout = 0;
        skyIndex = stageSkies[layout][currentStage][skyVariant];
        selectLandscape(skyVariant);
        if (skyIndex != -1) {
            BUILD_SKY();
        }
    }
}

#undef CREATE_SKY_TASK
#undef BUILD_SKY

void updateSky(void *task)
{
    SkyDome *sky = (SkyDome *)task;
    if (skyIndex != -1) {
        if (++sky->degrees >= 360)
            sky->degrees = 0;
        sky->offset += skyPresets[skyIndex].scroll;
        if (sky->offset > 1.0f)
            sky->offset -= 1.0f;
        sky->secondOffset += skyPresets[skyIndex].secondScroll;
        if (sky->secondOffset > 1.0f)
            sky->secondOffset -= 1.0f;
        if (++sky->ticks > 60000)
            sky->ticks = 0;
        emptyTask(task);
        setSkyOffsets(sky->offset, sky->secondOffset);
    }
}

void setSkyOffsets(float offset, float second)
{
    skyOffset = FLOAT_COMPONENT(offset);
    secondSkyOffset = FLOAT_COMPONENT(second);
}

void stopSky()
{
    if (skyDome) {
        destroyTask(skyDome);
        skyDome = 0;
        skyVariant = 0;
    }
    skyReady = 0;
}

void startLandscape()
{
    Task *sky = createTask(updateLandscape, 51, sizeof(Task), "lands");
    int layout;
    if (sky) {
        sky->alternate = updateLandscape;
        sky->group = 17;
        if (stageLayout < 3)
            layout = stageLayout;
        else
            layout = 0;
        landscapeIndex = stageLandscapes[layout][currentStage][0];
        landscapeActive = 1;
    }
}

void updateLandscape(void *task)
{
    Task *landscape = (Task *)task;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        landscapeActive = 0;
    }
}

void selectLandscape(int index)
{
    int layout;
    if (stageLayout < 3)
        layout = stageLayout;
    else
        layout = 0;
    landscapeIndex = stageLandscapes[layout][currentStage][index];
}
