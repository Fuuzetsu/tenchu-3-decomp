#include "block_pool.h"
#include "model_motion.h"
#include "legacy_files.h"
#include "view.h"

extern void *graphicsDevice;

extern Vec4 defaultLightScale;

void initLegacyJoints(const JointLink *links, const JointOffset *offsets,
                      unsigned short count, JointPose *poses)
{
    const JointLink *link = links;
    JointPose *joint = poses;
    JointPose *donor;
    int i;
    if (count <= 1) {
        joint->parent = (JointPose *)-1;
        joint->flags = 0;
        copyMatrix(&joint->current, &identity);
        copyMatrix(&joint->world, &joint->current);
        setOrigin(&joint->position);
        setOrigin(&joint->velocity);
        return;
    }
    for (i = 0; i < count; ++i) {
        if (link->parent == 0xffff)
            joint->parent = (JointPose *)-1;
        else
            joint->parent = &poses[link->parent];
        joint->flags = 0;
        copyMatrix(&joint->current, &identity);
        copyMatrix(&joint->world, &joint->current);
        joint->position.x = joint->velocity.x = offsets->x;
        joint->position.y = joint->velocity.y = offsets->y;
        joint->position.z = joint->velocity.z = offsets->z;
        joint->velocity.w = 1.0f;
        joint->position.w = 1.0f;
        ++offsets;
        ++joint;
        ++link;
    }
    joint = &poses[31];
    donor = &poses[10];
    joint->parent = donor->parent;
    joint->flags = 0;
    copyVector(&joint->position, &donor->position);
    copyVector(&joint->velocity, &donor->velocity);
    joint = &poses[32];
    donor = &poses[11];
    joint->parent = &poses[31];
    joint->flags = 0;
    copyVector(&joint->position, &donor->position);
    copyVector(&joint->velocity, &donor->velocity);
}

void initSharedModel(ModelLighting *model, const int *offset, unsigned variant,
                     LegacyModel *mesh, int mode)
{
#define HIGHLIGHT 1
#include "legacy_setup.inl"
#undef HIGHLIGHT
    model->legacy = mesh;
    model->legacyShared = 1;
}

void initStageProp(ModelLighting *model, const int *offset, unsigned variant,
                   LegacyModel *mesh, int mode)
{
#define HIGHLIGHT 0
#include "legacy_setup.inl"
#undef HIGHLIGHT
    model->legacy = mesh;
    model->legacyShared = 1;
}

void initLegacyFile(ModelLighting *model, const int *offset, unsigned variant,
                    const char *path, signed char mode)
{
#define HIGHLIGHT 1
#include "legacy_setup.inl"
#undef HIGHLIGHT
    LegacyModel *owned = acquireLegacyInstance();
    owned->open(graphicsDevice, path, mode);
    model->legacy = owned;
    model->legacyShared = 0;
}

void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant,
                    int file, signed char mode)
{
    initLegacyFile(model, offset, variant, legacyFiles[file], mode);
}
