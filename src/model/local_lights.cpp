#include "game_state.h"
#include "linkage.h"
#include "model_render.h"

DATA_SECTION Vec4 shadowDirection = {};
DATA_SECTION int areaLightCount = 0;

void setShadowDirection(const ModelLights *settings, const ApiMatrix *world)
{
    int current = 0;
    ApiVector3 position(world->rows[3].x, world->rows[3].y, world->rows[3].z);
    ApiVector3 vector(0, 0, 0), relative;
    float lightRange = 100.0f;
    float d = 0.0f;
    int number = 0;
    Light *pool[64];

    for (current = 0; current < areaLightCount; ++current)
        pool[number + current] = &lights[current + FirstAreaLight];
    number += areaLightCount;
    for (current = 0; current < dynamicLightCount; ++current)
        pool[number + current] = &lights[current + FirstDynamicLight];
    number += dynamicLightCount;
    for (current = 0; current < number; ++current) {
        Light *source = pool[current];
        relative.x = position.x - source->position.x;
        relative.y = position.y + source->position.y;
        relative.z = position.z - source->position.z;
        d = apiLength3(&relative);
        lightRange = source->radius * settings->radiusScale;
        if (source->radius <= 0.0f)
            continue;
        if (d != 0.0f)
            relative /= d;
        if (d > lightRange)
            d = lightRange;
        d = 1.0f - d / lightRange;
        relative.y = 0.0f;
        vector += relative * d;
    }
    ApiMatrix inverse;
    apiInverse(&inverse, 0, world);
    vector.y += -0.75f;
    inverse.rows[3].x = inverse.rows[3].y = inverse.rows[3].z = 0.0f;
    apiTransformCoord(&vector, &vector, &inverse);
    shadowDirection.x = vector.x;
    shadowDirection.y = vector.y;
    shadowDirection.z = vector.z;
}

void transformModelLights(ModelLights *settings, const ApiMatrix *world)
{
    ApiVector3 point;
    Vec4 lightSum;
    lightSum.x = 0.0f;
    lightSum.y = 0.0f;
    lightSum.z = 0.0f;
    lightSum.w = 0.0f;
    ApiMatrix inverse;
    apiInverse(&inverse, 0, world);
    for (int i = 0; i < 3; ++i) {
        point.x = lights[settings->nearest[i]].position.x;
        point.y = -lights[settings->nearest[i]].position.y;
        point.z = lights[settings->nearest[i]].position.z;
        apiTransformCoord(&point, &point, &inverse);
        settings->positions[i].x = point.x;
        settings->positions[i].y = point.y;
        settings->positions[i].z = point.z;
        settings->positions[i].w = lights[settings->nearest[i]].radius * settings->radiusScale;
        settings->colors[i].x = lights[settings->nearest[i]].color.x;
        settings->colors[i].y = lights[settings->nearest[i]].color.y;
        settings->colors[i].z = lights[settings->nearest[i]].color.z;
        if (i == 2 && (gameMode == InMission || gameMode == SkillDemonstration || gameMode == 2)) {
            settings->positions[i].w = 1000000.0f;
            settings->colors[i].x *= 0.8f;
            settings->colors[i].y *= 0.8f;
            settings->colors[i].z *= 0.8f;
        } else {
            settings->colors[i].x *= settings->lightScale;
            settings->colors[i].y *= settings->lightScale;
            settings->colors[i].z *= settings->lightScale;
            float attenuation = apiLength3(&point) / settings->positions[i].w;
            if (attenuation > 1.0f)
                attenuation = 1.0f;
            attenuation = 1.0f - attenuation;
            attenuation *= attenuation;
            lightSum.x += settings->colors[i].x * attenuation;
            lightSum.y += settings->colors[i].y * attenuation;
            lightSum.z += settings->colors[i].z * attenuation;
        }
    }
    lightSum.x -= settings->ambient.x;
    lightSum.y -= settings->ambient.y;
    lightSum.z -= settings->ambient.z;
    if (lightSum.x < 0.0f)
        lightSum.x = 0.0f;
    if (lightSum.y < 0.0f)
        lightSum.y = 0.0f;
    if (lightSum.z < 0.0f)
        lightSum.z = 0.0f;
    settings->ambient.x -= lightSum.x * 0.05f;
    settings->ambient.y -= lightSum.y * 0.05f;
    settings->ambient.z -= lightSum.z * 0.05f;
    if (settings->ambient.x < 0.0f)
        settings->ambient.x = 0.0f;
    if (settings->ambient.y < 0.0f)
        settings->ambient.y = 0.0f;
    if (settings->ambient.z < 0.0f)
        settings->ambient.z = 0.0f;
}
