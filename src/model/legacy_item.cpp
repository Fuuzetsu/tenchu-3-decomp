#include "model_render.h"
#include "render.h"

void drawLegacyItem(int id)
{
    LegacyModel *mesh;
    if (id < 71)
        mesh = &legacyItems[id];
    else if (id >= 71 && id <= 106)
        mesh = &legacyEquipment[id - 71];
    else
        return;

    ModelLights settings;
    ApiMatrix world;
    GetTransform(WorldSlot, &world);
    ModelLighting model;
    float strength;
    model.position.x = world.rows[3].x;
    model.position.y = 0.0f - world.rows[3].y;
    model.position.z = world.rows[3].z;
    nearestLights(&model, &strength, &model.position);
    settings.nearest[0] = model.nearest[0];
    settings.nearest[1] = model.nearest[1];
    settings.nearest[2] = model.nearest[2];
    settings.nearest[3] = model.nearest[3];
    settings.radiusScale = 2.5f;
    settings.lightScale = 2.0f;
    settings.specular = 0.05f;
    settings.colors[0].x = 0.4f;
    settings.colors[0].y = 0.4f;
    settings.colors[0].z = 0.4f;
    settings.colors[0].w = 0.8f;
    settings.ambient.x = 0.6f;
    settings.ambient.y = 0.6f;
    settings.ambient.z = 0.6f;
    settings.ambient.w = 0.8f;
    setLegacyLights(&settings);
    mesh->draw();
}
