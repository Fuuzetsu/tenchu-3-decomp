#include "stage.h"

Mission *mission;

int testPlayerBox(const StageBox *box, int inside)
{
    if (mission->player->position.x >= box->minX &&
        mission->player->position.x <= box->maxX &&
        mission->player->position.z <= box->maxZ &&
        mission->player->position.z >= box->minZ &&
        mission->player->position.y <= box->maxY &&
        mission->player->position.y >= box->minY)
        return inside;
    return 1;
}

void centerOnBox(const StageBox *box, Vec4 *position, int axis)
{
    switch (axis) {
    case 2: case 3:
        position->z = (box->minZ - box->maxZ) / 2.0f + box->maxZ;
        break;
    default:
        position->x = (box->maxX - box->minX) / 2.0f + box->minX;
    }
}
