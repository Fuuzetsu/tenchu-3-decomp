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

extern "C" float sinf(float radians);
extern "C" float cosf(float radians);

float sineDegrees(int degrees)
{
    return sinf((float)degrees / 180.0f * PI);
}

float cosineDegrees(int degrees)
{
    return cosf((float)degrees / 180.0f * PI);
}

float sine(float radians)
{
    return sinf(radians);
}

float approximateTangent(float radians)
{
    float x = radians;
    int index = (int)(x / (PI * 0.5f) + (x >= 0.0f ? 0.5f : -0.5f));
    // Preserve the game's reduction, including the subtraction of the
    // index itself and the small correction applied afterwards.
    x = x - index + index * 4.454455e-6f;
    float square = x * x;
    float tail = 0.0f;
    int n;
    for (n = 19; n >= 3; n -= 2)
        tail = square / (n - tail);
    float tangent = x / (1.0f - tail);
    if (index & 1)
        return tangent != 0.0f ? -1.0f / tangent : 0.0f;
    return tangent;
}

float cosine(float radians)
{
    return cosf(radians);
}
