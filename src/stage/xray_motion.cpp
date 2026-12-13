#include "xray.h"
#include "game_math.h"
#include "linkage.h"

DATA_SECTION float xrayMoveTime = 0;
DATA_SECTION float xraySecondTime = 0;

#define SCALE xrayScale[effect->type]

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4060) // Both static layers retain a second layout switch with no cases.
#endif

void updateXRayBackground(XRay *effect, XRayLayer *layer)
{
    switch (layer->phase) {
    case 0:
        layer->x = 0.0f * SCALE;
        layer->y = 0.0f * SCALE;
        layer->halfWidth = xrayWidth[effect->type] * 0.5f * SCALE;
        layer->halfHeight = xrayHeight[effect->type] * 0.5f * SCALE;
        switch (effect->type) {
        case 1: layer->y = -25.0f * SCALE; break;
        case 2: layer->y = -18.0f * SCALE; break;
        }
        ++layer->phase;
        break;
    case 1:
        switch (effect->type) {}
        break;
    }
}

void updateXRayMask(XRay *effect, XRayLayer *layer)
{
    switch (layer->phase) {
    case 0:
        layer->x = 0.0f * SCALE;
        layer->y = 0.0f * SCALE;
        layer->halfWidth = xrayWidth[effect->type] * 0.5f * SCALE;
        layer->halfHeight = xrayHeight[effect->type] * 0.5f * SCALE;
        switch (effect->type) {
        case 1:
            layer->x = -15.0f * SCALE;
            layer->halfWidth = 50.0f * SCALE;
            layer->halfHeight = 50.0f * SCALE;
            break;
        case 2:
            layer->halfWidth = 36.0f * SCALE;
            layer->halfHeight = 36.0f * SCALE;
            break;
        case 6:
            layer->halfHeight += 10.0f * SCALE;
            break;
        }
        ++layer->phase;
        break;
    case 1:
        switch (effect->type) {}
        break;
    }
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

void updateXRayMoving(XRay *effect, XRayLayer *layer)
{
    switch (layer->phase) {
    case 0:
        switch (effect->type) {
        case 0:
            layer->x = -4.0f * SCALE;
            layer->y = -4.0f * SCALE;
            layer->pivotX = -4.0f * SCALE;
            layer->pivotY = -4.0f * SCALE;
            layer->halfWidth = 32.0f * SCALE;
            layer->halfHeight = 32.0f * SCALE;
            layer->timer = 5;
            layer->unknown2c = 1;
            break;
        case 1:
            layer->x = -5.0f * SCALE;
            layer->y = 8.0f * SCALE;
            layer->pivotX = -12.0f * SCALE;
            layer->pivotY = 2.0f * SCALE;
            layer->halfWidth = 32.0f * SCALE;
            layer->halfHeight = 18.0f * SCALE;
            xrayMoveTime = 3.0f;
            layer->timer = 5 + truncateFloat(xrayMoveTime);
            layer->dx = -10.0f * SCALE / xrayMoveTime;
            layer->dy = 7.0f * SCALE / xrayMoveTime;
            layer->unknown2c = 1;
            break;
        case 2:
            layer->x = 7.0f * SCALE;
            layer->y = -3.0f * SCALE;
            layer->pivotX = 7.0f * SCALE;
            layer->pivotY = -19.0f * SCALE;
            layer->halfWidth = 16.0f * SCALE;
            layer->halfHeight = 24.0f * SCALE;
            xrayMoveTime = 2.0f;
            layer->timer = 5 + truncateFloat(xrayMoveTime);
            layer->dx = -4.0f * SCALE / xrayMoveTime;
            layer->dy = 12.0f * SCALE / xrayMoveTime;
            layer->unknown2c = 1;
            break;
        case 3:
            layer->x = -43.0f * SCALE;
            layer->y = 9.0f * SCALE;
            layer->pivotX = 0.0f * SCALE;
            layer->pivotY = 0.0f * SCALE;
            layer->halfWidth = 16.0f * SCALE;
            layer->halfHeight = 2.0f * SCALE;
            xrayMoveTime = 5.0f;
            layer->timer = 15 + truncateFloat(xrayMoveTime);
            layer->dx = 30.0f * SCALE / xrayMoveTime;
            layer->unknown2c = 1;
            break;
        case 4:
            layer->x = 48.0f * SCALE;
            layer->y = -2.0f * SCALE;
            layer->pivotX = 0.0f * SCALE;
            layer->pivotY = 0.0f * SCALE;
            layer->halfWidth = 16.0f * SCALE;
            layer->halfHeight = 24.0f * SCALE;
            xrayMoveTime = 5.0f;
            layer->timer = 10 + truncateFloat(xrayMoveTime);
            layer->dx = -29.0f * SCALE / xrayMoveTime;
            layer->dy = -6.0f * SCALE / xrayMoveTime;
            layer->unknown2c = 1;
            break;
        case 6:
            layer->x = -10.0f * SCALE;
            layer->y = -10.0f * SCALE;
            layer->pivotX = 0.0f;
            layer->pivotY = 0.0f;
            layer->halfWidth = 8.0f * SCALE;
            layer->halfHeight = 8.0f * SCALE;
            xrayMoveTime = 2.0f;
            layer->timer = 15 + truncateFloat(xrayMoveTime);
            layer->dx = 8.0f * SCALE / xrayMoveTime;
            layer->unknown2c = 1;
            break;
        }
        layer->scale = 1.0f;
        layer->angle = 0.0f;
        ++layer->phase;
        break;

    case 1:
        switch (effect->type) {
        case 0:
            if (layer->timer == 14)
                layer->scale = 1.06f;
            else if (layer->timer == 18)
                layer->scale = 0.96f;
            else
                layer->scale = 1.0f;
            ++layer->timer;
            if (layer->timer >= 30)
                layer->timer = 0;
            break;
        case 1:
            if (layer->timer && layer->timer <= truncateFloat(xrayMoveTime)) {
                layer->angle = wrapAngle(layer->angle - 2.607522f / xrayMoveTime);
                layer->x += layer->dx;
                layer->y += layer->dy;
            }
            if (layer->timer)
                --layer->timer;
            else {
                layer->timer = 3;
                ++layer->phase;
            }
            break;
        case 2:
            if (layer->timer && layer->timer <= truncateFloat(xrayMoveTime)) {
                layer->angle = wrapAngle(layer->angle - 1.0367256f / xrayMoveTime);
                layer->x += layer->dx;
                layer->y += layer->dy;
            }
            if (layer->timer)
                --layer->timer;
            else {
                layer->timer = 3;
                ++layer->phase;
            }
            break;
        case 3:
            if (layer->timer && layer->timer <= truncateFloat(xrayMoveTime)) {
                layer->x += layer->dx;
            }
            if (layer->timer)
                --layer->timer;
            else {
                layer->timer = 3;
                ++layer->phase;
            }
            break;
        case 4:
            if (layer->timer && layer->timer <= truncateFloat(xrayMoveTime)) {
                layer->angle = wrapAngle(layer->angle + 0.53407079f / xrayMoveTime);
                layer->x += layer->dx;
                layer->y += layer->dy;
            }
            if (layer->timer)
                --layer->timer;
            else {
                layer->timer = 3;
                ++layer->phase;
            }
            break;
        case 6:
            if (layer->timer && layer->timer <= truncateFloat(xrayMoveTime)) {
                layer->angle = wrapAngle(layer->angle - 0.78539819f / xrayMoveTime);
                layer->x += layer->dx;
            }
            if (layer->timer)
                --layer->timer;
            else {
                layer->timer = 3;
                ++layer->phase;
            }
            break;
        }
        break;

    case 2:
        // Brief recoil after the approach.
        switch (effect->type) {
        case 1:
            if (layer->timer) {
                layer->angle = wrapAngle(layer->angle + 0.15707964f / xrayMoveTime);
                --layer->timer;
            }
            break;
        case 2:
            if (layer->timer) {
                layer->angle = wrapAngle(layer->angle + 0.09424778f / xrayMoveTime);
                --layer->timer;
            }
            break;
        case 3:
            if (layer->timer) {
                layer->x -= layer->dx * 0.05f;
                --layer->timer;
            }
            break;
        case 4:
            if (layer->timer) {
                layer->angle = wrapAngle(layer->angle - 0.09424778f / xrayMoveTime);
                --layer->timer;
            }
            break;
        case 6:
            if (layer->timer) {
                layer->angle = wrapAngle(layer->angle + 0.09424778f / xrayMoveTime);
                --layer->timer;
            }
            break;
        }
        break;
    }
}

void updateXRaySecond(XRay *effect, XRayLayer *layer)
{
    switch (layer->phase) {
    case 0:
        switch (effect->type) {
        case 0:
            layer->x = 56.0f * SCALE;
            layer->y = 56.0f * SCALE;
            layer->pivotX = 0.0f * SCALE;
            layer->pivotY = 0.0f * SCALE;
            layer->halfWidth = 24.0f * SCALE;
            layer->halfHeight = 24.0f * SCALE;
            xraySecondTime = 15.0f;
            layer->timer = 30 + truncateFloat(xraySecondTime);
            layer->dx = -53.0f * SCALE / xraySecondTime;
            layer->dy = -48.0f * SCALE / xraySecondTime;
            layer->unknown2c = 1;
            break;
        case 4:
            layer->x = -48.0f * SCALE;
            layer->y = 11.0f * SCALE;
            layer->pivotX = 0.0f * SCALE;
            layer->pivotY = 0.0f * SCALE;
            layer->halfWidth = 16.0f * SCALE;
            layer->halfHeight = 24.0f * SCALE;
            xraySecondTime = 5.0f;
            layer->timer = 10 + truncateFloat(xraySecondTime);
            layer->dx = 31.0f * SCALE / xraySecondTime;
            layer->dy = -3.0f * SCALE / xraySecondTime;
            layer->unknown2c = 1;
            break;
        }
        layer->scale = 1.0f;
        layer->angle = 0.0f;
        ++layer->phase;
        break;

    case 1:
        switch (effect->type) {
        case 0:
            if (layer->timer && layer->timer <= truncateFloat(xraySecondTime)) {
                layer->x += layer->dx;
                layer->y += layer->dy;
            }
            if (layer->timer)
                --layer->timer;
            break;
        case 4:
            if (layer->timer && layer->timer <= truncateFloat(xraySecondTime)) {
                layer->angle = wrapAngle(layer->angle - 0.53407079f / xraySecondTime);
                layer->x += layer->dx;
                layer->y += layer->dy;
            }
            if (layer->timer)
                --layer->timer;
            else {
                layer->timer = 3;
                ++layer->phase;
            }
            break;
        }
        break;

    case 2:
        // Brief recoil after the approach.
        switch (effect->type) {
        case 4:
            if (layer->timer) {
                layer->angle = wrapAngle(layer->angle + 0.09424778f / xraySecondTime);
                --layer->timer;
            }
            break;
        }
        break;
    }
}
