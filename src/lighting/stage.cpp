#include "lighting.h"
#include "linkage.h"

extern void setOrigin(Vec4 *point);

DATA_SECTION Vec4 initialLightPosition = {0, 0, 0, 1};
DATA_SECTION Vec4 initialLightColor = {0, 0, 0, 1};
DATA_SECTION LightVolume lightVolumes[VolumeCount] = {};
DATA_SECTION int volumeUpdate = 0;

void resetLights()
{
    int i;
    for (i = 0; i < LightCount; ++i) {
        lights[i].enabled = 0;
        lights[i].position = initialLightPosition;
        lights[i].color = initialLightColor;
        lights[i].radius = 1.0f;
        ambientColors[i] = initialLightColor;
        lights[i].type = 0;
    }
    volumeUpdate = lightUpdate = 0;
    for (i = 0; i < VolumeCount; ++i) {
        setOrigin(&lightVolumes[i].position);
        lightVolumes[i].radius = 0.0f;
        lightVolumes[i].minY = 0.0f;
        lightVolumes[i].mask = 0;
    }
}

int loadLightVolume(int index, const VolumePreset *source)
{
    LightVolume *volume = &lightVolumes[index];
    volume->position.x = source->x;
    volume->position.y = source->y;
    volume->position.z = source->z;
    volume->position.w = 1.0f;
    volume->radius = source->radius;
    volume->minY = source->minY;
    volume->mask = source->mask;
    volume->radiusSquared = (int)(source->radius * source->radius);
    return 1;
}

void loadStageLighting(int stage)
{
    StageLighting *preset = &stageLighting[stage];
    int index;
    LightPreset *entry;
    VolumePreset *volume;
    ambientColors[0].x = preset->ambient.x;
    ambientColors[0].y = preset->ambient.y;
    ambientColors[0].z = preset->ambient.z;
    ambientColors[0].w = 1.0f;
    entry = preset->lights;
    for (index = 0; index < preset->lightCount; ++index) {
        loadLight(index, entry);
        ++entry;
    }
    volume = preset->volumes;
    if (volume) {
        for (index = 0; index < preset->volumeCount; ++index) {
            loadLightVolume(index, volume);
            ++volume;
        }
    }
    if (stage == 16) {
        ambientColors[1].x = 0.02f;
        ambientColors[1].y = 0.02f;
        ambientColors[1].z = 0.02f;
        ambientColors[1].w = 1.0f;
    }
}

void loadAreaLights(const LightPreset *source, int *index, int count)
{
    const LightPreset *light = source;
    for (; count > 0; --count) {
        loadLight(*index, light);
        ++*index;
        ++light;
    }
}

void disableRemainingLights(int *index)
{
    for (; *index < AreaLightEnd; ++*index)
        enableLight(*index, 0);
}

void clearAreaLights()
{
    for (int i = FirstAreaLight; i < AreaLightEnd; ++i)
        enableLight(i, 0);
}
