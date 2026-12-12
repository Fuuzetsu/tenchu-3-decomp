#include "stage_props.h"
#include "stage.h"
#include "linkage.h"
#include "model_motion.h"
#include "model_draw.h"

int checkModelResource(void *data, int mode);

DATA_SECTION int bambooPieceFiles[6][3] = {
    {174, 175, 173}, {180, 181, 179}, {186, 187, 185},
    {192, 193, 191}, {198, 199, 197}, {204, 205, 203}
};
DATA_SECTION int bambooPieceOffsets[6][3] = {
    {0x7d70, 0xadc0, 0x5d40}, {0x12d20, 0x15440, 0x110d0},
    {0x1ce60, 0x1f540, 0x1b250}, {0x271f0, 0x29500, 0x26180},
    {0x32910, 0x35920, 0x31300}, {0x3e080, 0x40850, 0x3d460}
};
DATA_SECTION Vec4 bambooPiecePositions[6][3] = {
    {{0, -112, 0, 0}, {0, -112, 0, 0}, {-6, -300, 0, 0}},
    {{0, -110, 0, 0}, {0, -110, 0, 0}, {2, -223, 0, 0}},
    {{0, -110, 0, 0}, {0, -110, 0, 0}, {-2, -225, 0, 0}},
    {{0, -150, 0, 0}, {0, -150, 0, 0}, {0, -375, -15, 0}},
    {{0, -112, 0, 0}, {0, -112, 0, 0}, {0, -375, -10, 0}},
    {{0, -112, 0, 0}, {0, -112, 0, 0}, {0, -450, 30, 0}}
};

void initShardSlots()
{
    int i;
    for (i = 0; i < 16; ++i) {
        if (currentStage == 1)
            shardSlots[i].task = (PropShard *)createTask(updateBambooPiece, 356, sizeof(PropShard), "b_bmb");
        else
            shardSlots[i].task = (PropShard *)createTask(updateShard, 356, sizeof(PropShard), "b_bmb");
        if (shardSlots[i].task) {
            shardSlots[i].task->unknownDC = 2;
            switch (currentStage) {
            case 1:
                initLegacyItem(&shardSlots[i].task->model, 0, 0,
                               bambooPieceFiles[shardSlots[i].prop % 6][shardSlots[i].mode % 3], 1);
                break;
            case 0:
            case 16:
            case 28:
                initLegacyItem(&shardSlots[i].task->model, 0, 0,
                               shardFiles0[shardSlots[i].prop % 5][i % 10], 1);
                break;
            case 4:
                initLegacyItem(&shardSlots[i].task->model, 0, 0, shardFiles4[1][i % 8], 1);
                break;
            case 29:
                initLegacyItem(&shardSlots[i].task->model, 0, 0,
                               shardFiles29[shardSlots[i].prop % 3][i % 10], 1);
                break;
            case 30:
                initLegacyItem(&shardSlots[i].task->model, 0, 0,
                               shardFiles30[shardSlots[i].prop % 3][i % 10], 1);
            }
            initBaseMotion(&shardSlots[i].task->model, 0);
            shardSlots[i].task->slot = i;
            shardSlots[i].flags = 0;
            shardSlots[i].task->alternate = drawShard;
            shardSlots[i].task->group = 16;
        }
    }
}

#define SLOT shardSlots[part->slot]
#define LOCAL_POSITION bambooPiecePositions[SLOT.prop][SLOT.mode]

void updateBambooPiece(void *task)
{
    PropShard *part = (PropShard *)task;
    unsigned char *data;
    if (stageSignals & 1) {
        part->update = releaseShard;
        part->alternate = 0;
        return;
    }
    if (!(SLOT.flags & ShardActive))
        return;
    if (SLOT.flags & ShardStarting) {
        part->phase = 210;
        copyVector(&part->model.position, &part->launch);
        part->model.rotation.x = 0.0f;
        part->model.rotation.y = part->model.position.w;
        part->model.position.w = 1.0f;
        part->spinY = (renderFrame & 1) ? -0.0019198622f : 0.0019198622f;
        part->model.position.x += LOCAL_POSITION.x;
        part->model.position.y += LOCAL_POSITION.y;
        part->model.position.z += LOCAL_POSITION.z;
        data = stageObjectData + bambooPieceOffsets[SLOT.prop][SLOT.mode];
        part->model.base = data;
        checkModelResource(data, 0);
        SLOT.flags &= ~ShardStarting;
        part->velocity.x = 0.0f;
        part->velocity.y = 0.12f;
        part->velocity.z = -0.24f;
        part->velocity.w = 0.0f;
        copyVector(&part->launch, &LOCAL_POSITION);
    }
    if (part->phase < 180) {
        if (part->launch.y < 0.0f) {
            addVector(&part->model.position, &part->model.position, &part->velocity);
            part->launch.y += part->velocity.y;
            if (part->phase < 126)
                part->velocity.y += 0.4f;
        } else {
            if (part->velocity.y > 0.0f)
                scaleXYZ(&part->velocity, &part->velocity, -0.3f);
            if (part->launch.y > 0.0f) {
                addVector(&part->model.position, &part->model.position, &part->velocity);
                part->launch.y += part->velocity.y;
            }
        }
    }
    if (part->phase < 120) {
        part->model.rotation.x += part->spinY;
        part->model.rotation.z += (randomUnit() + -0.5f) * 2.0f;
        part->spinY *= 1.018f;
    }
    if (part->phase) {
        --part->phase;
        if (part->phase <= 30)
            part->model.lightScale.w -= 4.0f;
    } else {
        SLOT.flags &= ~ShardActive;
        part->model.lightScale.w = 128.0f;
        return;
    }
    initBaseMotion(&part->model, 0);
    drawModel(&part->model, 0);
}
