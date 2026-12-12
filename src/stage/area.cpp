#include "stage.h"

AreaMap *areaMaps[16];

// Maps start at ground height. Positive Y is clamped to the first
// layer, and movement in negative Z advances the row in each layer.
signed char lookupArea(const Vec4 *position, signed char map)
{
    Vec4 mapPos;
    float layerIndex;
    int dataOffset, cellColumn, mapZ, stride;
    if (!areaMaps[map])
        return -1;
    copyVector(&mapPos, position);
    if (mapPos.y > 0.0f)
        mapPos.y = 0.0f;
    layerIndex = (0.0f - mapPos.y) / areaMaps[map]->layerHeight;
    if (layerIndex >= areaMaps[map]->layers)
        layerIndex = areaMaps[map]->layers - 1.0f;
    dataOffset = areaMaps[map]->layerOffsets[truncateFloat(layerIndex)];

    mapPos.x -= areaMaps[map]->originX;
    mapPos.z += areaMaps[map]->zOffset;
    if (mapPos.x >= 0.0f && mapPos.x <= areaMaps[map]->width &&
        mapPos.z <= 0.0f && mapPos.z >= areaMaps[map]->minZ) {
        cellColumn = truncateFloat(mapPos.x / areaMaps[map]->cellSize);
        mapZ = truncateFloat((0.0f - mapPos.z) / areaMaps[map]->cellSize);
        stride = truncateFloat(areaMaps[map]->width / areaMaps[map]->cellSize);
        return ((signed char *)areaMaps[map] + dataOffset)[cellColumn + mapZ * stride];
    }
    return -1;
}

signed char stageArea(const Vec4 *position, signed char map)
{
    signed char area = lookupArea(position, map);
    if (area != -1)
        return area;
    return 0;
}
