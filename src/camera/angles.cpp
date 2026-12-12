#include "view.h"

extern "C" float atan2f(float y, float x);
extern "C" float sinf(float radians);
extern "C" float cosf(float radians);

#define PI 3.14159265f
#define FULL_TURN (2.0f * PI)

// MSVC 7.1 loads the Y and Z values into SSE registers for these
// lower-bound comparisons. The comma expression forces that load.
#define LOAD_ANGLE(value) ((void)0, (value))

void matrixAngles(Vec4 *angles, const Matrix4 *basis)
{
    // Keep the scalar workspace in frame order. The two auxiliary
    // angles are the sum and difference of the X and Z rotations.
    struct {
        float cosSum, m11, difference, m20;
        float m01, divisor, m10, m02;
        float sinSum, oneMinus, cosDifference, sinDifference;
        float sum, m00, m12;
    } r;

    r.m00 = basis->rows[0].x;
    r.m10 = basis->rows[1].x;
    r.m20 = basis->rows[2].x;
    r.m01 = basis->rows[0].y;
    r.m11 = basis->rows[1].y;
    r.m02 = basis->rows[0].z;
    r.m12 = basis->rows[1].z;
    r.divisor = 1.0f + r.m20;
    r.oneMinus = 1.0f - r.m20;

    if (r.oneMinus == 0.0f) {
        r.sinSum = r.m01;
        r.cosSum = r.m11;
        r.sinDifference = 0.0f;
        r.cosDifference = 1.0f;
    } else if (r.divisor == 0.0f) {
        r.sinSum = 0.0f;
        r.cosSum = 1.0f;
        r.sinDifference = -r.m01;
        r.cosDifference = r.m11;
    } else {
        r.sinSum = (r.m12 + r.m01) / r.divisor;
        r.cosSum = (r.m11 - r.m02) / r.divisor;
        r.sinDifference = (r.m12 - r.m01) / r.oneMinus;
        r.cosDifference = (r.m11 + r.m02) / r.oneMinus;
    }
    r.sum = atan2f(r.sinSum, r.cosSum);
    r.difference = atan2f(r.sinDifference, r.cosDifference);
    angles->x = (r.sum + r.difference) / 2.0f;
    angles->z = (r.sum - r.difference) / 2.0f;

    while (angles->x > PI)
        angles->x -= FULL_TURN;
    while (angles->x < -PI)
        angles->x += FULL_TURN;
    while (angles->z > PI)
        angles->z -= FULL_TURN;
    while (LOAD_ANGLE(angles->z) < -PI)
        angles->z += FULL_TURN;

    // Recover cos(Y) using the larger of |sin(Z)| and |cos(Z)|.
    if ((angles->z >= PI / 4 && angles->z <= 3 * PI / 4) ||
        (angles->z <= -PI / 4 && angles->z >= -3 * PI / 4))
        r.divisor = -r.m10 / sinf(angles->z);
    else
        r.divisor = r.m00 / cosf(angles->z);
    angles->y = atan2f(r.m20, r.divisor);
    while (angles->y > PI)
        angles->y -= FULL_TURN;
    while (LOAD_ANGLE(angles->y) < -PI)
        angles->y += FULL_TURN;
    angles->w = 1.0f;
}
