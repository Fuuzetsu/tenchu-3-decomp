#include "water.h"

void initRipple(Ripple *ripple)
{
    ripple->phase = 0;
    ripple->amplitude = randomUnit() + 2.0f;
    ripple->loss = 0.0f;
    ripple->radius = 0;
    ripple->column = randomBelow(64);
    ripple->row = randomBelow(64);
    ripple->delay = (short)(randomBelow(16) + 3);
    ripple->period = 40;
    ripple->length = 512;
    ripple->speed = randomBelow(3) + 16;
    ripple->decay = 0.004f;
    ripple->once = 0;
}

double rippleSample(Water *water, float amplitude, unsigned char phase)
{
    return (double)water->wave[phase] * amplitude;
}

void updateRipple(Water *water, Ripple *ripple, float *heights)
{
    struct {
        int x, bottom, left, right, top, centerY, y, centerX;
    } area;
    if (ripple->delay-- > 0)
        return;
    for (area.y = 0; area.y < 400; ++area.y)
        heights[area.y] = 0.0f;

    // Radius has four fractional bits. The wave table wraps every 256 samples.
    for (area.y = 0; area.y < ripple->length / ripple->period; ++area.y) {
        if ((area.x = (ripple->radius >> 4) - area.y) < 0)
            break;
        if (area.x > 255)
            continue;
        heights[area.x] = (float)-rippleSample(water, ripple->amplitude,
                                      (unsigned char)(area.y * ripple->period + ripple->phase));
    }
    ripple->radius += ripple->speed;
    ripple->phase += 2;
    ripple->loss += ripple->decay;
    area.centerX = ripple->column - 1;
    area.centerY = ripple->row - 1;
    if (water->clearHeights) {
        for (area.y = 0; area.y <= 64; ++area.y)
            for (area.x = 0; area.x <= 64; ++area.x)
                water->points[area.y][area.x].y = 0.0f;
        water->clearHeights = 0;
    }

    if ((area.left = area.centerX - (ripple->radius >> 4)) < 0)
        area.left = 0;
    if ((area.right = (ripple->radius >> 4) + area.centerX) > 64)
        area.right = 64;
    if ((area.top = area.centerY - (ripple->radius >> 4)) < 0)
        area.top = 0;
    if ((area.bottom = (ripple->radius >> 4) + area.centerY) > 64)
        area.bottom = 64;
    for (area.y = area.top; area.y <= area.bottom; ++area.y)
        for (area.x = area.left; area.x <= area.right; ++area.x)
            water->points[area.y][area.x].y +=
                heights[water->distances[area.y + 64 - area.centerY][area.x + 64 - area.centerX]];

    ripple->amplitude -= ripple->loss;
    if ((ripple->radius >> 4) > 268 || ripple->amplitude < 0.0f) {
        if (ripple->once)
            ripple->active = 0;
        else
            initRipple(ripple);
    }
}

Ripple *addRipple(Water *water, int column, int row, float amplitude, int period,
                  int length, int speed, float decay)
{
    Ripple *ripple = acquireRipple(water);
    if (ripple) {
        // Only a randomized splash resets the delay left in the slot.
        if (amplitude == 0.0f) {
            initRipple(ripple);
            ripple->column = column;
            ripple->row = row;
        } else {
            ripple->column = column;
            ripple->row = row;
            ripple->radius = 0;
            ripple->loss = 0.0f;
            ripple->phase = 0;
            ripple->amplitude = amplitude;
            ripple->period = period;
            ripple->length = length;
            ripple->speed = speed;
            ripple->decay = decay;
        }
        ripple->once = 1;
        return ripple;
    }
    return 0;
}

Ripple *acquireRipple(Water *water)
{
    int n;
    Ripple *p;
    for (n = 0; n < 24; ++n) {
        p = &water->ripples[n];
        if (!p->active) {
            p->active = 1;
            return p;
        }
    }
    return 0;
}
