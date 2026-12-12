#include "lighting.h"
#include "linkage.h"

DATA_SECTION Light lights[LightCount] = {};
DATA_SECTION Vec4 ambientColors[LightCount] = {};
DATA_SECTION int dynamicLightCount = 0;
DATA_SECTION int lightUpdate = 0;

int loadLight(int index, const LightPreset *source)
{
    // setLight overwrites both fourth components after the vector copies.
    return setLight(index, (const Vec4 *)source, (const Vec4 *)&source->red,
                    source->radius, source->enabled, source->flags);
}

void clearDynamicLights()
{
    for (int i = FirstDynamicLight; i < LightCount; ++i)
        lights[i].enabled = 0;
    dynamicLightCount = 0;
}

int addDynamicLight(const Vec4 *position, const Vec4 *color, float radius, int enabled, unsigned flags)
{
    // The original accepts count 16, giving a slot past the end.
    if (dynamicLightCount > DynamicLightCount)
        return 0;
    int index = dynamicLightCount + FirstDynamicLight;
    ++dynamicLightCount;
    lights[index].enabled = enabled != 0;
    lights[index].type = flags & 0xff;
    lights[index].flags = flags & ~0xff;
    lights[index].position = *position;
    lights[index].color = *color;
    lights[index].radius = radius;
    lights[index].position.w = 1.0f;
    lights[index].color.w = 0.0f;
    lightUpdate = 2;
    return 1;
}

int setLight(int index, const Vec4 *position, const Vec4 *color, float radius, int enabled, unsigned flags)
{
    if (index >= LightCount)
        return 0;
    lights[index].enabled = enabled != 0;
    lights[index].type = flags & 0xff;
    lights[index].flags = flags & ~0xff;
    lights[index].position = *position;
    lights[index].color = *color;
    lights[index].radius = radius;
    lights[index].position.w = 1.0f;
    lights[index].color.w = 0.0f;
    lightUpdate = 2;
    return 1;
}

int setLightColor(int index, const Vec4 *color)
{
    if (index >= LightCount)
        return 0;
    lights[index].color = *color;
    lightUpdate = 2;
    lights[index].color.w = 0.0f;
    return 1;
}

int enableLight(int index, int enabled)
{
    if (index >= LightCount)
        return 0;
    lights[index].enabled = enabled != 0;
    lightUpdate = 2;
    return 1;
}

int setAmbientColor(int index, const Vec4 *color)
{
    if (index >= LightCount)
        return 0;
    ambientColors[index] = *color;
    lightUpdate = 2;
    return 1;
}
