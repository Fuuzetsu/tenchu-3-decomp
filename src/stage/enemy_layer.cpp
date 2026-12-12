#include "enemy.h"
#include "linkage.h"

DATA_SECTION int (*selectEnemyLayer)(const Vec4 *position, int layer) = 0;

int enemyAreaLayer(const Vec4 *position, int layer)
{
    if (selectEnemyLayer)
        return selectEnemyLayer(position, layer);
    return layer;
}

// Layer zero is uninitialized. Once assigned, the area boundaries
// take precedence over the starting position.
int stage2EnemyLayer(const Vec4 *position, int layer)
{
    int area;
    if (!layer) {
        if (position->y > -800.0f) {
            if (position->x >= 4260.0f && position->x <= 6200.0f &&
                position->z <= -1460.0f && position->z >= -3245.0f)
                layer = 2;
            else
                layer = 1;
        } else {
            layer = 1;
        }
    }
    if (layer == 1) {
        area = stageArea(position, 0);
        if (area == 80 && position->x > 3810.0f)
            layer = 2;
        if (area == 87)
            layer = 2;
    } else {
        area = stageArea(position, 2);
        if (area == 85) {
            if (position->x <= 3810.0f)
                layer = 1;
        } else if (area == 86) {
            layer = 1;
        }
    }
    return layer;
}

int stage9EnemyLayer(const Vec4 *position, int layer)
{
    signed char area;
    if (!layer) {
        if (position->z >= -4200.0f)
            layer = 2;
        else if (position->y < -3150.0f)
            layer = 2;
        else
            layer = 1;
    }
    area = stageArea(position, 0);
    if (area == 20)
        layer = 1;
    else if (area == 21)
        layer = 2;
    return layer;
}
