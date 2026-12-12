#include "mission_event.h"
#include "stage_lights.h"

// Light commands contain a type and seven floats. The high
// byte gates hardware preset updates independently of the flame list.
void loadEventLights(EventManager *manager)
{
    LightPreset preset;
    unsigned type;
    unsigned *ptr;
    int remaining;
    if (!(manager->flags & 4))
        return;
    flames[0].count = 0;
    flames[1].count = 0;
    candles.count = 0;
    ptr = manager->lights;
    remaining = *ptr++;
    remaining &= 0xffffff;
    for (; remaining > 0; --remaining) {
        type = *ptr++;
        preset.x = *(float *)ptr++;
        preset.y = *(float *)ptr++;
        preset.z = *(float *)ptr++;
        preset.red = *(float *)ptr++;
        preset.green = *(float *)ptr++;
        preset.blue = *(float *)ptr++;
        preset.radius = *(float *)ptr++;
        preset.enabled = 1;
        preset.flags = 0;
        switch (type & 0xffff) {
        case 1:
            preset.flags |= 0x8000;
            flames[1].positions[flames[1].count].x = FLOAT_COMPONENT(preset.x);
            flames[1].positions[flames[1].count].y = FLOAT_COMPONENT(preset.y);
            flames[1].positions[flames[1].count].z = FLOAT_COMPONENT(preset.z);
            flames[1].positions[flames[1].count].w = 1.0f;
            flameLights[1][flames[1].count] = (short)((type & 0xff0000) >> 16);
            ++flames[1].count;
            break;
        case 2:
            preset.flags |= 0x4000;
            candles.positions[candles.count].x = FLOAT_COMPONENT(preset.x);
            candles.positions[candles.count].y = FLOAT_COMPONENT(preset.y);
            candles.positions[candles.count].z = FLOAT_COMPONENT(preset.z);
            candles.positions[candles.count].w = 1.0f;
            ++candles.count;
        }
        if (type & 0xff000000)
            loadLight((type & 0xff0000) >> 16, &preset);
    }
}
