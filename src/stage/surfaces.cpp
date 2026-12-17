#include "linkage.h"
#include "stage.h"

// Each stage translates the three surface bits on a face to a material.
DATA_SECTION unsigned char materials[13][8] = {
    {12, 0, 1, 9, 6, 13, 2, 2},
    {11, 0, 3, 13, 6, 2, 2, 2},
    {2, 0, 9, 6, 7, 2, 2, 2},
    {2, 0, 9, 6, 4, 5, 13, 8},
    {2, 0, 6, 13, 5, 14, 2, 2},
    {2, 0, 5, 15, 2, 2, 2, 2},
    {2, 6, 5, 2, 2, 2, 2, 2},
    {2, 0, 9, 6, 7, 10, 13, 2},
    {2, 0, 13, 2, 2, 2, 2, 2},
    {2, 0, 2, 2, 2, 2, 2, 2},
    {2, 0, 6, 13, 14, 2, 2, 2},
    {2, 0, 6, 13, 5, 2, 2, 2},
    {2, 0, 6, 13, 5, 2, 2, 2},
};

DATA_SECTION unsigned char *stageMaterials[31] = {
    materials[0], materials[1], materials[2], materials[3], materials[4],
    materials[5], materials[6], materials[7], materials[8], materials[8],
    materials[9], materials[9], materials[10], materials[11], materials[12],
    materials[2], materials[0], materials[9], materials[0], materials[0],
    materials[9], materials[9], materials[10], materials[11], materials[12],
    materials[2], materials[0], materials[0], materials[0], materials[3], materials[3]
};

int playerSurfaceFlags(Actor *actor)
{
    int flags = 0;
    switch (actorMaterial(actor)) {
    case 10:
    case 13:
    case 14:
    case 15:
        if (!isPlayerActor(actor))
            break;
        if (actor->stateFlags & 0x46)
            break;
        flags |= 1;
        if (actor->statusFlags & StatusDisguised)
            break;
        flags |= 2;
        break;
    }
    return flags;
}

unsigned char stageMaterial(unsigned char surface)
{
    unsigned char *row = stageMaterials[currentStage];
    return row[surface];
}

unsigned char actorMaterial(Actor *actor)
{
    unsigned char material = 0;
    if (actor)
        material = stageMaterial(actor->surface);
    return material;
}

void resetSurfaceView(Actor *actor)
{
    if (actorMaterial(actor) >= 13)
        actor->viewType = 0;
    else
        actor->viewType = 3;
}
