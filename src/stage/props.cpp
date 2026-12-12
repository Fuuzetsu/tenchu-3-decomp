#include "stage_props.h"
#include "body_list.h"
#include "linkage.h"
#include "stage.h"

DATA_SECTION short durability0[] = {1, 1, 1, 2, 2, 3};
DATA_SECTION short durability3[] = {3, 2};
DATA_SECTION short durability4[] = {1};
DATA_SECTION short durability29[] = {1, 1, 1};
DATA_SECTION short durability30[] = {1, 1, 1};
DATA_SECTION short *propDurability[31] = {
    durability0, 0, 0, durability3, durability4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    durability0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, durability0, durability29, durability30
};

void createStageProps()
{
    int i;
    CollisionGroup *group;
    for (i = 0; i < collisionGroupCount; ++i) {
        group = BOH_GROUP(i);
        if (group->flags & 0x80)
            createBreakable(group);
        if (group->flags & 0x40)
            createStageDoor(group);
    }
}

void createBreakable(CollisionGroup *geometry)
{
    Vec4 orientation, position, boxSize;
    float propRadius;
    BreakableProp *instance;
    if (handleStageProp(geometry))
        return;
    setOrigin(&orientation);
    instance = (BreakableProp *)createTask(initBreakable, 7000, sizeof(BreakableProp), "BackBO");
    instance->group = 16;
    instance->geometry = geometry;
    instance->unknownAC = 2;
    instance->durability = propDurability[currentStage][geometry->type & 0xff];
    instance->cooldown = 0;
    boxSize.x = geometry->max.x - geometry->min.x;
    boxSize.y = geometry->max.y - geometry->min.y;
    boxSize.z = geometry->max.z - geometry->min.z;
    boxSize.w = 1.0f;
    scaleXYZ(&position, &boxSize, 0.75f);
    propRadius = position.x;
    scaleXYZ(&position, &boxSize, 0.5f);
    position.x += geometry->min.x;
    position.y = geometry->max.y;
    position.z += geometry->min.z;
    initBody(instance, &position, &orientation, propRadius, -(boxSize.y - 10.0f), 20000);
    registerSecondaryBody(instance);
}

void createStageDoor(CollisionGroup *geometry)
{
    switch (currentStage) {
    case 0:
    case 2:
    case 3:
    case 16:
    case 17:
    case 29:
    case 30:
        registerDoor(geometry);
    }
}
