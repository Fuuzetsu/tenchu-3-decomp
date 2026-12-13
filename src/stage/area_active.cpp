#include "stage.h"
#include "game_state.h"
#include "linkage.h"

DATA_SECTION unsigned char loadedAreas[8] = {};
DATA_SECTION unsigned activeAreaMask = 0;
DATA_SECTION unsigned stage5AreaMasks[] = {
    ~0u, 0xe, 0xe, 0x1c, 0x38, 0xf0, 0xf0, 0x1e0, 0x3c0,
    0x700, 0xf00, 0x1c00, 0x7800, 0xf000, 0xe000, 0x1c000, 0x3c000, 0x38000
};

// Most missions test a bit per area. The same test is used for
// tracked actors and for fixed positions without a layer pointer.
#define PLAYER mission->player->position
signed char areaIsActive(const Vec4 *position, int *layer)
{
    unsigned areas;
    signed char area;
    float distanceSquared;
    if (missionFlags & 1)
        return 1;
    if (!stageActive)
        return 0;
    switch (currentStage) {
    case 0:
        switch (lookupArea(position, 1)) {
        case 1:
            if ((loadedAreas[0] & 0x7f) == 0)
                return 1;
            break;
        case 2:
            if ((loadedAreas[0] & 0x7f) == 1)
                return 1;
            break;
        case 3:
            if ((loadedAreas[0] & 0x7f) == 2)
                return 1;
            break;
        case 4: case 5:
            if ((loadedAreas[0] & 0x7f) == 4)
                return 1;
            if ((loadedAreas[0] & 0x7f) == 1)
                return 1;
            break;
        }
        return 0;
    case 1:
        area = lookupArea(position, 2);
        if (activeAreaMask == ~0u) {
            if (area == -1)
                return 1;
            return 0;
        }
        if (area == -1)
            return 0;
        areas = 1u << area;
        if (activeAreaMask & areas)
            return 1;
        return 0;
    case 2:
        if (!layer)
            area = lookupArea(position, 1);
        else if (*layer == 2)
            area = lookupArea(position, 3);
        else
            area = lookupArea(position, 1);
        if (area != -1) {
            areas = 1u << area;
            if (activeAreaMask & areas)
                return 1;
        }
        return 0;
    case 3:
        if (!mission->player)
            return 0;
        if (PLAYER.x < 10500.0f) {
            if (position->x >= 10500.0f)
                return 0;
            area = lookupArea(position, 2);
            if (gameplaySuspended()) {
                if (area == 25 || area == 21)
                    return 1;
                return 0;
            }
            if (area != -1) {
                areas = 1u << area;
                if (activeAreaMask & areas)
                    return 1;
            }
        } else {
            if (position->x < 10500.0f)
                return 0;
            area = lookupArea(position, 3);
            if (area != -1) {
                areas = 1u << area;
                if (activeAreaMask & areas)
                    return 1;
            }
            return 0;
        }
        // A miss on the low-X side falls through to stage 4's
        // distance and map-1 test.
    case 4:
        if (!mission->player)
            return 0;
        distanceSquared = horizontalDistanceSquared(&PLAYER, position);
        if (distanceSquared > 9000000.0f)
            return 0;
        area = lookupArea(position, 1);
        areas = 1u << area;
        if (activeAreaMask & areas)
            return 1;
        return 0;
    case 5:
        areas = stage5AreaMasks[lookupArea(position, 1)];
        if (activeAreaMask & areas)
            return 1;
        return 0;
    case 6:
        areas = 1u << stage6Area(position);
        if (activeAreaMask & areas)
            return 1;
        return 0;
    case 7:
        if (!layer)
            area = lookupArea(position, stage7Floor(position) + 4);
        else
            area = stage7Area(position, layer);
        areas = 1u << area;
        if (activeAreaMask & areas)
            return 1;
        return 0;
    case 8:
        if (!layer)
            return 1;
        area = lookupArea(position, 1);
        areas = 1u << area;
        if (activeAreaMask & areas)
            return 1;
        return 0;
    case 9:
        if (!layer)
            return 1;
        if (*layer == 1)
            area = lookupArea(position, 2);
        else
            area = lookupArea(position, 1);
        areas = 1u << area;
        if (activeAreaMask & areas)
            return 1;
        return 0;
    case 17:
        if (!mission->player)
            return 0;
        if (PLAYER.x < 10500.0f) {
            if (position->x < 10500.0f)
                return 1;
            return 0;
        }
        if (position->x >= 10500.0f)
            return 1;
        return 0;
    case 29:
        if (PLAYER.x < 6100.0f) {
            if (position->x < 6100.0f)
                return 1;
            return 0;
        }
        if (position->x >= 6100.0f)
            return 1;
        return 0;
    case 30:
        // Each region can see itself and its two neighbors. The
        // 5690 and 5700 thresholds intentionally differ.
        if (!mission->player)
            return 1;
        if (PLAYER.x < 5690 && PLAYER.z >= -3900) {
            if ((position->x < 5690 && position->z >= -3900) ||
                (position->x < 3700 && position->z < -3900) ||
                (position->x >= 5690 && position->x < 8300 && position->z >= -5000))
                return 1;
            return 0;
        }
        if (PLAYER.x < 3700 && PLAYER.z < -3900) {
            if ((position->x < 5690 && position->z >= -3900) ||
                (position->x < 3700 && position->z < -3900) ||
                (position->x >= 3700 && position->x < 5700 && position->z < -3900))
                return 1;
            return 0;
        }
        if (PLAYER.x >= 3700 && PLAYER.x < 5700 && PLAYER.z < -3900) {
            if ((position->x < 3700 && position->z < -3900) ||
                (position->x >= 3700 && position->x < 5700 && position->z < -3900) ||
                (position->x >= 5700 && position->z < -5000))
                return 1;
            return 0;
        }
        if (PLAYER.x >= 5700 && PLAYER.z < -5000) {
            if ((position->x >= 3700 && position->x < 5700 && position->z < -3900) ||
                (position->x >= 5700 && position->z < -5000) ||
                (position->x >= 8300 && position->z >= -5000))
                return 1;
            return 0;
        }
        if (PLAYER.x >= 8300 && PLAYER.z >= -5000) {
            if ((position->x >= 5700 && position->z < -5000) ||
                (position->x >= 8300 && position->z >= -5000) ||
                (position->x >= 5690 && position->x < 8300 && position->z >= -5000))
                return 1;
            return 0;
        }
        if (PLAYER.x >= 5690 && PLAYER.x < 8300 && PLAYER.z >= -5000) {
            if ((position->x < 5690 && position->z >= -3900) ||
                (position->x >= 8300 && position->z >= -5000) ||
                (position->x >= 5690 && position->x < 8300 && position->z >= -5000))
                return 1;
            return 0;
        }
        return 1;
    }
    return 1;
}
#undef PLAYER

unsigned char positionIsActive(const Vec4 *position)
{
    return areaIsActive(position, 0);
}
