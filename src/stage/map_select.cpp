#include "stage_maps.h"
#include "stage.h"
#include "linkage.h"

DATA_SECTION HeightMap *alternateHeightMap = 0;

HeightMap *firstHeightMap(Vec4 *position)
{
    return heightMaps[0];
}

// A Y coordinate of exactly one requests the separately selected
// map in slot 3. The stage can clear this pointer during transitions.
HeightMap *stage0HeightMap(Vec4 *position)
{
    unsigned char area;
    if (position->y == 1.0f)
        return alternateHeightMap;
    area = stageArea(position, 1);
    if (area == 4)
        area = 2;
    else if (area == 5)
        area = 1;
    else if (!area || area > 5)
        area = 0;
    else
        --area;
    return heightMaps[area];
}

HeightMap *stage1HeightMap(Vec4 *position)
{
    if (position->x >= 20000.0f)
        return heightMaps[3];
    switch (stageArea(position, 1)) {
    case 1:
        return heightMaps[0];
    case 2:
        if (position->z < -16100.0f)
            return heightMaps[0];
        return heightMaps[1];
    case 3:
        return heightMaps[1];
    case 4:
        return heightMaps[2];
    }
    return heightMaps[0];
}

HeightMap *stage3HeightMap(Vec4 *position)
{
    if (position->x >= 10500.0f)
        return heightMaps[2];
    if (position->z <= -7000.0f)
        return heightMaps[1];
    return heightMaps[0];
}

HeightMap *stage9HeightMap(Vec4 *position)
{
    if (position->x <= 4500.0f && position->z >= -6800.0f)
        return heightMaps[1];
    return heightMaps[0];
}

HeightMap *stage17HeightMap(Vec4 *position)
{
    if (position->x >= 10000.0f)
        return heightMaps[1];
    return heightMaps[0];
}

// The stage 30 loader only populates slot zero.
HeightMap *stage30HeightMap(Vec4 *position)
{
    if (position->x >= 10500.0f)
        return heightMaps[2];
    if (position->z <= -11000.0f)
        return heightMaps[1];
    return heightMaps[0];
}
