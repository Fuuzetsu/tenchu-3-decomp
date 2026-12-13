#include "character_menu.h"

extern "C" float sinf(float angle);

void updateSelectionLights(void *data)
{
    SelectionLights *current = (SelectionLights *)data;
    CharacterMenu *menu = current->menu;
    int i;
    float fast, wave;
    struct { float red, green, blue; } baseColor;
    if (menu->closing) {
        destroyTask(current);
        return;
    }
    switch (current->phase) {
    case 0:
        for (i = 0; i < 17; ++i)
            current->snapshot[i] = lights[i];
        current->fastAngle = 0;
        current->fastRate = 80;
        current->fastAmount = 0.143999f;
        current->fastBase = 0.985996f;
        current->slowAngle = 0;
        current->slowRate = 3.855927f;
        current->slowAmount = 0.231999f;
        current->slowBase = 0.9f;
        current->scale = 40;
        ++current->phase;
        break;
    case 1:
        current->fastAngle += current->fastRate * 0.017453292f;
        current->fastAngle = wrapAngle(current->fastAngle);
        current->slowAngle += current->slowRate * 0.017453292f;
        current->slowAngle = wrapAngle(current->slowAngle);
        // The Xbox task still runs both oscillators. Neither pass writes back to lights.
        for (i = 0; i < 17; ++i) {
            if (!(current->mask & (1 << i)))
                continue;
            if (current->mode & 1) {
                fast = (sinf(current->fastAngle) + 1) / 2 * current->fastAmount + current->fastBase;
                baseColor.red = current->snapshot[i].color.x * fast;
                baseColor.green = current->snapshot[i].color.y * fast;
                baseColor.blue = current->snapshot[i].color.z * fast;
            } else {
                baseColor.red = current->snapshot[i].color.x;
                baseColor.green = current->snapshot[i].color.y;
                baseColor.blue = current->snapshot[i].color.z;
            }
            if (current->mode & 2) {
                wave = (sinf(current->slowAngle) + 1) / 2 * current->slowAmount + current->slowBase;
                baseColor.red *= wave;
                baseColor.green *= wave;
                baseColor.blue *= wave;
            }
        }
        fast = menu->lightScale;
        fast -= 1;
        fast *= 10;
        wave = fast * current->scale;
        for (i = 0; i < 17; ++i) {
            if (!(current->mask & (1 << i)))
                continue;
        }
        break;
    }
}
