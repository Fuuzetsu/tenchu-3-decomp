#include "stage.h"
#include "linkage.h"

DATA_SECTION StageBox stage7LowerPassages[2] = {
    {740, 2900, 0, -1460, -1920, -3636},
    {3000, 3600, 0, -1460, -600, -1920}
};

signed char stage6Area(const Vec4 *position)
{
    signed char area = stageArea(position, 2);
    if (area == 9 && position->x >= 5730.0f && position->x <= 6000.0f &&
        position->z <= -1200.0f && position->z >= -1800.0f && position->y <= -3700.0f)
        return 10;
    return area;
}

// Without a stored layer, classify by height. Two passages extend
// the ground floor up into the next band.
signed char stage7Floor(const Vec4 *position)
{
    StageBox *box;
    if (position->y > -1240.0f)
        return 0;
    if (position->y > -1460.0f) {
        box = &stage7LowerPassages[0];
        if (position->x >= box->minX && position->x <= box->maxX &&
            position->z <= box->maxZ && position->z >= box->minZ)
            return 0;
        box = &stage7LowerPassages[1];
        if (position->x >= box->minX && position->x <= box->maxX &&
            position->z <= box->maxZ && position->z >= box->minZ)
            return 0;
        return 1;
    }
    if (position->y > -2940.0f)
        return 1;
    if (position->y > -5500.0f)
        return 2;
    return 3;
}

// A tracked actor keeps its map between stairways. The area is read
// from the old map and the change applies to the next query.
signed char stage7Area(const Vec4 *position, int *layer)
{
    signed char area;
    if (!*layer) {
        if (position->y > -1240.0f)
            *layer = 4;
        else if (position->y > -2940.0f)
            *layer = 5;
        else if (position->y > -5500.0f)
            *layer = 6;
        else
            *layer = 7;
    }
    area = stageArea(position, (signed char)*layer);
    switch (area) {
    case 4:
        if (position->y > -1240.0f)
            *layer = 4;
        else
            *layer = 5;
        break;
    case 7:
        if (position->y > -2940.0f)
            *layer = 5;
        else
            *layer = 6;
        break;
    case 16:
        if (position->y > -5500.0f)
            *layer = 6;
        else
            *layer = 7;
        break;
    }
    return area;
}
