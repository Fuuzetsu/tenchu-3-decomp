#include "lighting.h"

void selectStageLights(ModelLighting *model, int stage, int alternate)
{
    switch (stage) {
    case 8: case 9:
        if (model->ambientIndex != 8) {
            model->ambientIndex = 0;
            model->lightIndex = 1;
        }
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 16: case 17: case 26: case 28: case 29: case 30:
        switch (alternate) {
        case 0:
            if (model->ambientIndex != 8) {
                model->ambientIndex = 0;
                model->lightIndex = 1;
            }
            break;
        default:
            if (model->ambientIndex != 8) {
                model->ambientIndex = 3;
                model->lightIndex = 3;
            }
        }
    }
}

int inLightVolume(const Vec4 *point)
{
    LightVolume *current = lightVolumes;
    int i, matched = 0;
    Vec4 offset;
    IntVec4 signs;
    float dist;
    for (i = 0; i < VolumeCount; ++i) {
        if (current->mask & 0x80000000) {
            subtractVector(&offset, point, &current->position);
            truncateVector(&signs, &offset);
            if (offset.y > current->minY && offset.y < 0.0f) {
                // The quadrant counter survives the move to the next volume.
                if ((current->mask & 1) && signs.x <= 0 && signs.z <= 0)
                    ++matched;
                else if ((current->mask & 2) && signs.x <= 0 && signs.z >= 0)
                    ++matched;
                else if ((current->mask & 4) && signs.x >= 0 && signs.z >= 0)
                    ++matched;
                else if ((current->mask & 8) && signs.x >= 0 && signs.z <= 0)
                    ++matched;
                if (matched) {
                    dist = lengthSquaredXYZ(&offset);
                    if (dist < current->radiusSquared)
                        return 1;
                }
            }
        }
        ++current;
    }
    return 0;
}
