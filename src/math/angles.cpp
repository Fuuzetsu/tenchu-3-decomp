#include "game_math.h"

extern "C" float atan2f(float y, float x);
extern "C" float fabsf(float value);

#define PI 3.14159265f
#define FULL_TURN (2.0f * PI)

float absoluteValue(float value)
{
    // Round to single precision before returning through the x87 stack.
    volatile float result = fabsf(value);
    return result;
}

float wrapAngle(float angle)
{
    if (angle > 0.0f) {
        while (angle > PI)
            angle -= FULL_TURN;
    } else {
        while (angle < -PI)
            angle += FULL_TURN;
    }
    return angle;
}

signed char turnDistance(float *magnitude, float from, float to)
{
    float delta = to - from;
    int increasing;
    if (delta < 0.0f)
        increasing = 0;
    else
        increasing = 1;
    if (absoluteValue(delta) > PI)
        increasing = 1 - increasing;
    if (from > 0.0f && to < 0.0f) {
        to += FULL_TURN;
    } else if (from < 0.0f && to > 0.0f) {
        to -= FULL_TURN;
    } else {
        to -= from;
        *magnitude = absoluteValue(to);
        return increasing;
    }
    to -= from;
    to = absoluteValue(to);
    if (to > PI)
        to = FULL_TURN - to;
    *magnitude = to;
    return increasing;
}

float relativeAngle(float x, float z, float heading)
{
    float angle = atan2f(x, z) - heading;
    return wrapAngle(angle);
}

float headingXZ(float x, float z)
{
    float angle = atan2f(x, z);
    return wrapAngle(angle);
}

float headingTo(const Vec4 *from, const Vec4 *to)
{
    Vec4 direction;
    float angle;
    subtractPosition(&direction, to, from);
    angle = headingXZ(direction.x, direction.z);
    return wrapAngle(angle);
}
