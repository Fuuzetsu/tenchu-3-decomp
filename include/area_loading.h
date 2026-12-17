#pragma once

struct AreaRequest {
    signed char previous, next, slot, area;
};

extern AreaRequest areaQueue[16];
void resetAreaQueue();
signed char replaceAreaRequest(signed char slot, signed char area);
void queueArea(signed char slot, signed char area);
signed char popArea();
signed char areaQueueEmpty();

void resetAreaReads();
int submitAreaRead(const char *path, int offset, int size, void *buffer);
int pollAreaRead(int index);
extern int areaReadCount;

struct AreaGeometry {
    int slot, offset, bytes, mesh;
};

struct BindingShift {
    int count;
    int bytes[8];
};

extern BindingShift stage3BindingShifts[];

struct AreaBinding {
    int value;
    unsigned char slot, mesh;
    unsigned short mode;
};

struct AreaSlot {
    unsigned flags;
    AreaBinding *bindings;
};

struct AreaDestination {
    unsigned char slot, mesh;
};

extern AreaSlot areaSlots[8];
extern AreaBinding areaBindingBuffers[8][32];
extern struct StageMesh areaMeshes[8];
extern StageMesh *areaDrawMeshes[8];
extern struct StageDrawNode areaDrawNodes[8];
extern const char **areaMeshNames[31];
extern unsigned short areaDrawModes[8];
extern signed char areaLoadActive, pendingArea;
extern unsigned char areaLoadStep;
extern AreaGeometry *areaGeometry, *pendingGeometry;
extern AreaDestination *areaDestinations;
extern unsigned char firstArea, lastArea;
extern void (*onAreaChange)(signed char area);

int loadAreaGeometry();
void finishAreaLoad();
void updateAreaLoad(signed char area);
void requestArea(signed char area);
void checkAreaTransition(signed char destination);
int waitForAreaLoads();

enum { EmptyArea = 99, AreaReady = 0x80 };
struct AreaSlotSpec {
    int slot, bytes;
    unsigned flags;
};

struct StageAreaLayout {
    int count, first;
    AreaGeometry *geometry;
    AreaSlotSpec *slots;
};

struct AreaRange {
    unsigned char first, last;
};

struct ExtraAreaList {
    int count;
    struct AreaBlock *blocks;
};

extern StageAreaLayout *stageAreaLayouts[31];
extern AreaRange areaRanges[31];
extern ExtraAreaList extraAreaBlocks[31];
extern int stageLoadStep;
extern signed char stageSlotIndex;
extern signed char bindingIndex;
void initAreaLoading();
int loadInitialAreas();
void setAreaMeshNames();
