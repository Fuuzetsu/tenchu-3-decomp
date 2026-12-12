#include "stage_props.h"
#include "stage.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "legacy_files.h"
#include "terrain.h"

extern void *graphicsDevice;
int checkModelResource(void *data, int mode);
void drawShardShadow(const Vec4 *position, float floor, int frames);

#define BARREL0 {122, 123, 124, 125, 126, 122, 123, 124, 125, 126}
#define JAR0 {127, 128, 129, 130, 131, 128, 130, 127, 129, 131}
#define JAR4 {132, 133, 134, 135, 136, 133, 135, 134}
#define JAR29 {142, 143, 144, 145, 146, 143, 145, 142, 144, 146}
#define JAR30 {152, 153, 154, 155, 156, 153, 155, 152, 154, 156}
DATA_SECTION int shardFiles0[8][10] = {BARREL0, BARREL0, JAR0, JAR0, JAR0};
DATA_SECTION int shardFiles4[4][8] = {{0}, JAR4, JAR4, JAR4};
DATA_SECTION int shardFiles29[3][10] = {
    JAR29, JAR29, {137, 138, 139, 140, 141, 137, 138, 139, 140, 141}
};
DATA_SECTION int shardFiles30[3][10] = {
    JAR30, JAR30, {147, 148, 149, 150, 151, 147, 148, 149, 150, 151}
};

void findShardWall(PropShard *part)
{
    CollisionResult hit;
    Vec4 delta;
    part->flags = 0;
    if (absoluteValue(part->launch.x) + absoluteValue(part->launch.z) <= 1.0f)
        return;
    copyVector(&delta, &part->launch);
    delta.y = 0.0f;
    scaleXYZInPlace(&delta, (float)part->frames);
    if (traceStageLine(part, &delta, &hit, 0x40000, 0) && hit.count) {
        part->normalX = hit.face.normal.x;
        part->normalZ = hit.face.normal.z;
        part->wallX = hit.point.x;
        part->wallZ = hit.point.z;
        part->flags |= 1;
    }
}

void releaseShard(void *task)
{
    PropShard *part = (PropShard *)task;
    releaseLegacyModel(&part->model);
    destroyTask(part);
}

void drawShard(void *task)
{
    PropShard *part = (PropShard *)task;
    if (!(shardSlots[part->slot].flags & ShardActive))
        return;
    drawModel(&part->model, 0);
}

#define SLOT shardSlots[part->slot]

void updateShard(void *task)
{
    PropShard *part = (PropShard *)task;
    unsigned char *data;
    LegacyModel *legacy;
    int meshFile;
    if (stageSignals & 1) {
        part->update = releaseShard;
        part->alternate = 0;
        return;
    }
    if (!(SLOT.flags & ShardActive))
        return;
    if (SLOT.flags & ShardStarting) {
        data = stageObjectData + shardOffsets[currentStage][SLOT.prop][SLOT.piece];
        part->model.base = data;
        checkModelResource(data, 0);
        legacy = part->model.legacy;
        meshFile = -1;
        switch (currentStage) {
        case 0:
        case 16:
        case 28:
            meshFile = shardFiles0[SLOT.prop][SLOT.piece];
            break;
        case 4:
            meshFile = shardFiles4[SLOT.prop][SLOT.piece];
            break;
        case 29:
            meshFile = shardFiles29[SLOT.prop][SLOT.piece];
            break;
        case 30:
            meshFile = shardFiles30[SLOT.prop][SLOT.piece];
        }
        if (meshFile != -1) {
            legacy->close(0);
            legacy->open(graphicsDevice, legacyFiles[meshFile], 1);
        }
        part->phase = 0;
        part->frames = (part->slot & 15) + 1;
        SLOT.flags &= ~ShardStarting;
    }

    switch (part->phase) {
    case 0:
        if (part->frames-- > 0)
            return;
        initBaseMotion(&part->model, 0);
        part->frames = randomBelow(90) + 180;
        part->spinX = (randomUnit() + -0.5f) * 0.01f;
        part->spinY = (randomUnit() + -0.5f) * 0.1f;
        part->radius = 30.0f;
        part->model.lightScale.w = 128.0f;
        findShardWall(part);
        part->floor = terrainHeight(&part->position);
        part->position.y -= 50.0f;
        part->position.w = 1.0f;
        ++part->phase;
        return;
    case 1:
        if (part->position.y > part->floor) {
            part->position.y = part->floor;
            scaleXYZ(&part->launch, &part->launch, 0.3f);
            copyVector(&part->velocity, &part->launch);
            part->spinX = (randomUnit() + -0.5f) * part->spinX;
            part->spinY = (randomUnit() + -0.5f) * 0.1f * part->spinY;
        }
        if (part->flags & 1) {
            if (absoluteValue(part->position.x - part->wallX) <= 30.0f &&
                absoluteValue(part->position.z - part->wallZ) <= 30.0f) {
                if (part->normalX > part->normalZ) {
                    if (part->normalX * part->velocity.x < 0.0f)
                        part->velocity.x *= -1.0f;
                } else {
                    if (part->normalZ * part->velocity.z < 0.0f)
                        part->velocity.z *= -1.0f;
                }
                findShardWall(part);
            }
        }
        addDisplacement(&part->position, &part->position, &part->velocity);
        part->velocity.y += 0.3f;
    }
    updateModelBounds(&part->model);
    if (!part->frames--) {
        SLOT.flags &= ~ShardActive;
        return;
    }
    copyVector(&part->model.position, &part->position);
    part->model.rotation.x += part->spinX;
    part->model.rotation.y += part->spinY;
    part->model.rotation.x = wrapAngle(part->model.rotation.x);
    part->model.rotation.y = wrapAngle(part->model.rotation.y);
    advanceModelAnimation(&part->model);
    if (part->frames <= 60 && part->model.lightScale.w >= 2.13f)
        part->model.lightScale.w -= 2.13f;
    if (drawModel(&part->model, 0x7000) != -1)
        drawShardShadow(&part->position, part->floor, part->frames);
}
