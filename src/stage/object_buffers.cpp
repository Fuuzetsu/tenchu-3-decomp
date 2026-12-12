#include "block_pool.h"
#include "linkage.h"
#include "stage_props.h"

DATA_SECTION unsigned char *stageObjectData = 0;
DATA_SECTION unsigned char *stageEffectData = 0;
DATA_SECTION void *stageObjectExtra = 0;
DATA_SECTION void *stageEffectExtra = 0;
DATA_SECTION unsigned stageBlockCount = 0;
DATA_SECTION void *stageBlocks[16] = {};

void releaseObjectBuffers()
{
    resourcePool.release((void **)&stageObjectData);
    resourcePool.release(&stageObjectExtra);
    if (stageEffectData)
        resourcePool.release((void **)&stageEffectData);
    if (stageEffectExtra)
        resourcePool.release(&stageEffectExtra);
}

void releaseStageBlocks()
{
    unsigned i;
    for (i = 0; i < stageBlockCount; ++i)
        resourcePool.release(&stageBlocks[i]);
}
