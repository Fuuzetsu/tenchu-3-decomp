#include "area_lights.h"
#include "camera_control.h"

// More than one visible area can supply candidates. Keep the first
// arrival on ties and replace the farthest entry in place.
void selectAreaLights(AreaLights *list, const Vec4 *focus, const AreaLightGroup *group)
{
    struct {
        Vec4 position;
        int i;
        LightPreset *source;
        int j;
        LightPreset *presets;
        float distance;
        int replace;
        float farthest;
        int first;
    } s;
    s.presets = group->presets;
    s.first = FirstAreaLight;
    for (s.i = 0; s.i < group->count; ++s.i) {
        s.source = &s.presets[s.i];
        s.position.x = FLOAT_COMPONENT(s.source->x);
        s.position.y = FLOAT_COMPONENT(s.source->y);
        s.position.z = FLOAT_COMPONENT(s.source->z);
        s.position.w = 1.0f;
        s.distance = horizontalDistanceSquared(&s.position, focus);
        if (s.distance > 400.0f * 400.0f && !viewBoxIndex(0, &s.position))
            continue;
        if (list->count < AreaLightLimit) {
            list->entries[list->count].distance = FLOAT_COMPONENT(s.distance);
            list->entries[list->count].preset = s.source;
            ++list->count;
        } else {
            s.farthest = FLOAT_COMPONENT(s.distance);
            for (s.j = 0, s.replace = -1; s.j < list->count; ++s.j) {
                if (list->entries[s.j].distance > s.farthest) {
                    s.replace = s.j;
                    s.farthest = FLOAT_COMPONENT(list->entries[s.j].distance);
                }
            }
            if (s.replace != -1) {
                list->entries[s.replace].distance = FLOAT_COMPONENT(s.distance);
                list->entries[s.replace].preset = s.source;
            }
        }
    }
}

#define PLACE(list) \
    list.positions[list.count].x = source->x; \
    list.positions[list.count].y = source->y; \
    list.positions[list.count].z = source->z; \
    list.positions[list.count].w = 1.0f

void applyAreaLights()
{
    int current = FirstAreaLight;
    int i, g;
    LightPreset *source;
    flames[0].count = 0;
    flames[1].count = 0;
    flameContacts.count = 0;
    candles.count = 0;
    for (i = 0; i < areaLights.count; ++i) {
        source = areaLights.entries[i].preset;
        if (source->flags & 0x1000) {
            for (g = 0; g < stage4GroupCount; ++g) {
                if (stage4Groups[g].mask & source->mode)
                    break;
            }
            if (g != stage4GroupCount)
                continue;
        }
        loadLight(current, source);
        if (source->flags & 0x8000) {
            if (flames[0].count < flames[0].capacity) {
                PLACE(flames[0]);
                copyVector(&flameContacts.positions[flameContacts.count], &flames[0].positions[flames[0].count]);
                flameLights[0][flames[0].count] = (short)current;
                ++flames[0].count;
                ++flameContacts.count;
            }
        } else if ((source->flags & 0x800) || (source->flags & 0x400)) {
            if (flames[1].count < flames[1].capacity) {
                PLACE(flames[1]);
                if (!(source->flags & 0x400)) {
                    copyVector(&flameContacts.positions[flameContacts.count], &flames[1].positions[flames[1].count]);
                    ++flameContacts.count;
                }
                flameLights[1][flames[1].count] = (short)current;
                ++flames[1].count;
            }
        } else if (source->flags & 0x4000) {
            if (candles.count < candles.capacity) {
                PLACE(candles);
                ++candles.count;
            }
        }
        ++current;
    }
    disableRemainingLights(&current);
}
#undef PLACE
