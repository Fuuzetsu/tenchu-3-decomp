#include "bamboo.h"
#include "stage_props.h"
#include "stage.h"

void createStage29Prop(CollisionGroup *geometry);
int handleProp2(CollisionGroup *geometry, unsigned char variant);
int handleProp4(CollisionGroup *geometry, unsigned char variant);
int handleProp5(CollisionGroup *geometry, unsigned char variant);
int handleProp7(CollisionGroup *geometry);
int handleProp9(CollisionGroup *geometry);

// Stages sharing the standard breakable handler still have separate
// call sites in the dispatch. The constant returns share machine code.
int handleProp0(CollisionGroup *, unsigned char) { return 0; }
int handleProp6(CollisionGroup *) { return 1; }
int handleProp16(CollisionGroup *, unsigned char) { return 0; }
int handleProp28(CollisionGroup *, unsigned char) { return 0; }
int handleProp30(CollisionGroup *, unsigned char) { return 0; }

int handleProp1(CollisionGroup *geometry, unsigned short variant)
{
    if (geometry->index < 10) {
        registerStage1Prop(geometry);
        return 1;
    }
    return 0;
}

int handleProp3(CollisionGroup *geometry, unsigned char variant)
{
    switch (variant) {
    case 0:
        if (stageLayout != 2)
            geometry->flags |= GroupDisabled;
        break;
    default:
        geometry->flags |= GroupDisabled;
    }
    return 1;
}

int handleProp29(CollisionGroup *geometry, unsigned char variant)
{
    switch (geometry->index) {
    case 3:
        createStage29Prop(geometry);
        return 1;
    }
    return 0;
}

int handleStageProp(CollisionGroup *geometry)
{
    switch (currentStage) {
    case 0:  return handleProp0(geometry, geometry->variant);
    case 1:  return handleProp1(geometry, geometry->variant);
    case 2:  return handleProp2(geometry, geometry->variant);
    case 3:  return handleProp3(geometry, geometry->variant);
    case 4:  return handleProp4(geometry, geometry->variant);
    case 5:  return handleProp5(geometry, geometry->variant);
    case 6:  return handleProp6(geometry);
    case 7:  return handleProp7(geometry);
    case 9:  return handleProp9(geometry);
    case 16: return handleProp16(geometry, geometry->variant);
    case 28: return handleProp28(geometry, geometry->variant);
    case 29: return handleProp29(geometry, geometry->variant);
    case 30: return handleProp30(geometry, geometry->variant);
    }
    return 0;
}
