#include "area_loading.h"
#include "linkage.h"
#include "resource.h"

struct AreaRead {
    short active, phase;
    const char *path;
    void *buffer;
    int offset, bytes;
};

DATA_SECTION AreaRead areaReads[16] = {};
DATA_SECTION int areaReadCount = 0;
DATA_SECTION signed char areaReadReady = 0;

void resetAreaReads()
{
    int index;
    areaReadCount = 0;
    for (index = 0; index < 16; ++index)
        areaReads[index].active = 0;
}

int submitAreaRead(const char *path, int offset, int size, void *buffer)
{
    int index;
    for (index = 0; index < 16; ++index) {
        if (!areaReads[index].active) {
            areaReads[index].active = 1;
            areaReads[index].phase = 0;
            areaReads[index].path = path;
            areaReads[index].offset = offset;
            areaReads[index].bytes = size;
            areaReads[index].buffer = buffer;
            ++areaReadCount;
            return index;
        }
    }
    return -1;
}

// There is a single completion byte for all slots. The area loader
// advances one request at a time, even if another slot is occupied.
int pollAreaRead(int index)
{
    int completed = 0;
    if (areaReads[index].active) {
        switch (areaReads[index].phase) {
        case 0:
            areaReadReady = 0;
            if (readResource(areaReads[index].path, areaReads[index].buffer,
                             areaReads[index].offset, areaReads[index].bytes, &areaReadReady) <= 0)
                break;
            ++areaReads[index].phase;
        case 1:
            if (!areaReadReady)
                break;
            ++areaReads[index].phase;
        case 2:
            ++completed;
            areaReads[index].active = 0;
            --areaReadCount;
            break;
        }
    }
    return completed;
}
