#include "area_loading.h"
#include "fade.h"
#include "linkage.h"
#include "screen.h"
#include "stage.h"

DATA_SECTION AreaGeometry *areaGeometry = 0;
DATA_SECTION AreaDestination *areaDestinations = 0;
DATA_SECTION unsigned char firstArea = 0;
DATA_SECTION unsigned char lastArea = 0;
DATA_SECTION void (*onAreaChange)(signed char area) = 0;

void updateAreaLoad(signed char area)
{
    switch (areaLoadActive) {
    case 1:
        finishAreaLoad();
        return;
    }
    if (!areaLoadActive) {
        area = popArea();
        if (area == -1)
            return;
        if ((loadedAreas[areaGeometry[area].slot] & ~AreaReady) != areaGeometry[area].mesh) {
            if (onAreaChange)
                onAreaChange(area);
            pendingGeometry = &areaGeometry[area];
            areaLoadActive = 1;
            areaLoadStep = 0;
            pendingArea = area;
        }
    }
}

void requestArea(signed char area)
{
    if (firstArea <= area && area <= lastArea && pendingArea != area)
        queueArea((signed char)areaGeometry[area].slot, area);
    updateAreaLoad(-1);
}

int waitForAreaLoads()
{
    updateAreaLoad(-1);
    if (areaLoadActive == 1)
        return 0;
    if (!areaQueueEmpty())
        return 0;
    return 1;
}

// Map values starting at 100 name transitions. Dim the screen while
// the destination mesh is missing, then restore it once marked ready.
void checkAreaTransition(signed char destination)
{
    unsigned char index;
    if (!areaDestinations)
        return;
    if (destination < 100)
        return;
    destination -= 100;
    index = loadedAreas[areaDestinations[destination].slot];
    if (!(index & AreaReady) || (index & 0x7f) != areaDestinations[destination].mesh) {
        if (!(gameFlags & 0x2000000)) {
            gameFlags |= 0x82000000;
            gameFlags |= 0x1000000;
            startFade(15, ToHalfBlack);
            if (areaDestinations) {
                for (index = 0; ; ++index) {
                    if (areaGeometry[index].mesh == areaDestinations[destination].mesh) {
                        queueArea(areaDestinations[destination].slot, index);
                        break;
                    }
                }
            }
        }
    } else if (gameFlags & 0x2000000) {
        gameFlags &= ~0x82000000;
        gameFlags &= ~0x1800000;
        startFade(15, FromHalfBlack);
    }
}
