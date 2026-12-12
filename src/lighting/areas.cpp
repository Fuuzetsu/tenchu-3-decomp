#include "light_patch.h"

struct RaisedArea {
    float minX, maxX, minY, maxZ, minZ;
};

RaisedArea stage3RaisedAreas[] = {
    {5300, 5799, -1400, -3600, -4299},
    {6000, 6499, -1400, -3600, -4299},
    {6000, 6499, -1400, -4500, -5199}
};

int stage0Lighting(Actor *actor)
{
    switch (stageArea(&actor->stagePosition, 2)) {
    case 1: case 2:
        if (inRectLightPatch(&stage0Patches[0], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage0Patches[1], &actor->stagePosition))
            return 1;
        break;
    case 3: case 4:
        if (inRectLightPatch(&stage0Patches[2], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage0Patches[3], &actor->stagePosition))
            return 1;
        break;
    case 5:
        if (inRectLightPatch(&stage0Patches[4], &actor->stagePosition))
            return 1;
        break;
    case 6:
        if (inRectLightPatch(&stage0Patches[5], &actor->stagePosition))
            return 1;
        break;
    case 7:
        if (inRectLightPatch(&stage0Patches[6], &actor->stagePosition))
            return 1;
    }
    return 0;
}

int stage1Lighting(Actor *actor)
{
    signed char area = stageArea(&actor->stagePosition, 3);
    switch (area) {
    case 1: case 15:
        if (inRectLightPatch(&stage1Patches[0], &actor->stagePosition))
            return 1;
        if (lightPatchTriangle(&stage1Patches[14], &actor->stagePosition))
            return 1;
        break;
    case 4: case 5:
        if (inRectLightPatch(&stage1Patches[3], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage1Patches[4], &actor->stagePosition))
            return 1;
        break;
    case 36: case 37:
        if (lightPatchTriangle(&stage1Patches[35], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage1Patches[36], &actor->stagePosition))
            return 1;
        break;
    case 12: case 13:
        if (inRectLightPatch(&stage1Patches[11], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage1Patches[12], &actor->stagePosition))
            return 1;
        break;
    case 16: case 17:
        if (lightPatchTriangle(&stage1Patches[15], &actor->stagePosition))
            return 1;
        if (lightPatchTriangle(&stage1Patches[16], &actor->stagePosition))
            return 1;
        break;
    case 21: case 22: case 23: case 25:
        if (inRectLightPatch(&stage1Patches[20], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage1Patches[21], &actor->stagePosition))
            return 1;
        if (lightPatchTriangle(&stage1Patches[22], &actor->stagePosition))
            return 1;
        if (lightPatchTriangle(&stage1Patches[24], &actor->stagePosition))
            return 1;
        break;
    case 26: case 27:
        if (inRectLightPatch(&stage1Patches[25], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage1Patches[26], &actor->stagePosition))
            return 1;
        break;
    case 34: case 35:
        if (lightPatchTriangle(&stage1Patches[33], &actor->stagePosition))
            return 1;
        if (lightPatchTriangle(&stage1Patches[34], &actor->stagePosition))
            return 1;
        break;
    case 18: case 19: case 20:
        if (lightPatchTriangle(&stage1Patches[17], &actor->stagePosition))
            return 1;
        if (lightPatchTriangle(&stage1Patches[18], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage1Patches[19], &actor->stagePosition))
            return 1;
        break;
    case 33:
        if (lightPatchTriangle(&stage1Patches[area - 1], &actor->stagePosition))
            return 1;
        break;
    default:
        if (missionFlags & 2) {
            if (actor->stagePosition.x >= 20000.0f &&
                inRectLightPatch(&stage1Patches[10], &actor->stagePosition))
                return 1;
        } else {
            if (inRectLightPatch(&stage1Patches[area - 1], &actor->stagePosition))
                return 1;
        }
    }
    return 0;
}

int stage2Lighting(Actor *actor)
{
    switch (stageArea(&actor->stagePosition, 4)) {
    case 1:
        if (inRectLightPatch(&stage2Patches[0], &actor->stagePosition))
            return 1;
    }
    return 0;
}

int stage3Lighting(Actor *actor)
{
    signed char area;
    if (actor->stagePosition.x > 10500.0f)
        return 4;
    area = stageArea(&actor->stagePosition, 4);
    switch (area) {
    case 1: case 2: case 3:
        --area;
        if (actor->stagePosition.y < stage3RaisedAreas[area].minY)
            break;
        if (actor->stagePosition.x >= stage3RaisedAreas[area].minX &&
            actor->stagePosition.x <= stage3RaisedAreas[area].maxX &&
            actor->stagePosition.z <= stage3RaisedAreas[area].maxZ &&
            actor->stagePosition.z >= stage3RaisedAreas[area].minZ)
            return 1;
        break;
    case 4:
        return 2;
    case 5:
        if (actor->stagePosition.y > -880.0f)
            return 3;
        break;
    case 6:
        if (inSlopedLightPatch(&stage3Patches[0], &actor->stagePosition))
            return 1;
        return inSlopedLightPatch(&stage3Patches[1], &actor->stagePosition);
    case 7:
        return lightPatchTriangle(&stage3Patches[2], &actor->stagePosition);
    case 8:
        if (lightPatchTriangle(&stage3Patches[3], &actor->stagePosition))
            return 1;
        if (inSlopedLightPatch(&stage3Patches[4], &actor->stagePosition))
            return 1;
        if (inSlopedLightPatch(&stage3Patches[5], &actor->stagePosition))
            return 1;
        break;
    case 9:
        return inRectLightPatch(&stage3Patches[6], &actor->stagePosition);
    case 10:
        if (inRectLightPatch(&stage3Patches[7], &actor->stagePosition))
            return 1;
        if (inSlopedLightPatch(&stage3Patches[8], &actor->stagePosition))
            return 1;
        if (inSlopedLightPatch(&stage3Patches[9], &actor->stagePosition))
            return 1;
    }
    return 0;
}

int stage4Lighting(Actor *actor)
{
    switch (stageArea(&actor->stagePosition, 2)) {
    case 1:
        return inRectLightPatch(&stage4Patches[0], &actor->stagePosition);
    default:
        return 0;
    }
}

int stage5Lighting(Actor *actor)
{
    signed char area = stageArea(&actor->stagePosition, 3);
    switch (area) {
    case -1: case 0:
        return 0;
    case 4:
        --area;
        if (lightPatchTriangle(&stage5Patches[area], &actor->stagePosition))
            return 1;
        break;
    case 1: case 2:
        --area;
        if (inRectLightPatch(&stage5Patches[area++], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage5Patches[area], &actor->stagePosition))
            return 1;
        break;
    case 8: case 9:
        --area;
        if (inRectLightPatch(&stage5Patches[area++], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage5Patches[area], &actor->stagePosition))
            return 1;
        break;
    case 10: case 11: case 12:
        --area;
        if (inRectLightPatch(&stage5Patches[area++], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage5Patches[area++], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage5Patches[area], &actor->stagePosition))
            return 1;
        break;
    case 14: case 15: case 16: case 17:
        --area;
        if (inRectLightPatch(&stage5Patches[area++], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage5Patches[area++], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage5Patches[area++], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage5Patches[area], &actor->stagePosition))
            return 1;
        break;
    case 20: case 21:
        --area;
        if (inRectLightPatch(&stage5Patches[area++], &actor->stagePosition))
            return 1;
        if (inRectLightPatch(&stage5Patches[area], &actor->stagePosition))
            return 1;
        break;
    default:
        --area;
        if (inRectLightPatch(&stage5Patches[area], &actor->stagePosition))
            return 1;
    }
    return 0;
}

int stage6Lighting(Actor *actor)
{
    switch (stageArea(&actor->stagePosition, 3)) {
    case 1:
        if (inRectLightPatch(&stage6Patches[0], &actor->stagePosition))
            return 1;
    }
    return 0;
}

int stage7Lighting(Actor *actor)
{
    signed char area = stageArea(&actor->stagePosition, actor->areaLayer + 4);
    if (area > 0) {
        if (inRectLightPatch(&stage7Patches[area - 1], &actor->stagePosition))
            return 1;
    }
    return 0;
}

int stage17Lighting(Actor *actor)
{
    switch (stageArea(&actor->stagePosition, 2)) {
    case 1:
        if (inRectLightPatch(&stage17Patches[0], &actor->stagePosition))
            return 1;
        break;
    case 2:
        if (inRectLightPatch(&stage17Patches[1], &actor->stagePosition))
            return 1;
    }
    return 0;
}

int stage26Lighting(Actor *actor)
{
    // The tenth record is present in the table but skipped by this loop.
    for (int i = 0; i < 9; ++i) {
        if (i < 7) {
            if (inRectLightPatch(&stage26Patches[i], &actor->stagePosition))
                return 1;
        } else {
            if (lightPatchTriangle(&stage26Patches[i], &actor->stagePosition))
                return 1;
        }
    }
    return 0;
}

int alwaysAlternateLighting(Actor *actor)
{
    return 1;
}
