#include "game_math.h"
#include "game_state.h"
#include "linkage.h"
#include "mission.h"

extern "C" int abs(int value);

DATA_SECTION Vec4 footprints[64] = {};
DATA_SECTION float footprintRange = 0;
DATA_SECTION int footprintFrames[64] = {};
DATA_SECTION int footprintCount = 0;
DATA_SECTION int newestFootprint = 0;
DATA_SECTION Task *footprintManager = 0;

void updateFootprints(void *data)
{
    int old, index;
    int left = footprintCount;
    if (left) {
        while (left) {
            --left;
            index = newestFootprint - left;
            index &= 63;
            if (!left)
                footprintFrames[index] = getTimer(SessionFrames);
            old = footprintFrames[index];
            if (abs(getTimer(SessionFrames) - old) > 300) {
                --footprintCount;
                footprints[index].y = 10000;
            }
        }
    }
}

void startFootprints()
{
    newestFootprint = 0;
    footprintCount = 0;
    footprintRange = 200;
    for (int i = 0; i < 64; ++i)
        footprints[i].y = 10000;
    footprintManager = createTask(updateFootprints, 0, sizeof(Task), "FotMAN");
}

void stopFootprints()
{
    destroyTask(footprintManager);
}
