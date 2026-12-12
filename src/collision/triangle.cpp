#include "stage_collision.h"

extern "C" float sqrtf(float);
float separationSquared(const Vec4 *a, const Vec4 *b);

void traceSubtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    subtractPosition(out, a, b);
}

void traceOffset(Vec4 *out, const Vec4 *a, const Vec4 *dir, float amount)
{
    offsetAlong(out, a, dir, amount);
}

float traceDot(const Vec4 *a, const Vec4 *b)
{
    float dot = dotXYZ(a, b);
    return dot;
}

float traceDistance(const Vec4 *a, const Vec4 *b)
{
    float distance = separationSquared(a, b);
    distance = sqrtf(distance);
    return distance;
}

void copyTriangle(StageTriangle *out, const StageTriangle *in)
{
    *out = *in;
}

void triangleVertices(Vec4 *a, Vec4 *b, Vec4 *c, const StageTriangle *in)
{
    copyVector(a, &in->a);
    copyVector(b, &in->b);
    copyVector(c, &in->c);
}

void getTriangleFace(CollisionFace *out, const StageTriangle *in)
{
    makeCollisionFace(out, in);
}

void makeCollisionFace(CollisionFace *out, const StageTriangle *in)
{
    Vec4 ab, ac;
    copyVector(&out->a, &in->a);
    copyVector(&out->b, &in->b);
    copyVector(&out->c, &in->c);
    copyVector(&out->storedNormal, &in->normal);
    subtractPosition(&ab, &in->b, &in->a);
    subtractPosition(&ac, &in->c, &in->a);
    crossXYZ(&out->normal, &ac, &ab);
    normalizeXYZ(&out->normal);
    out->flags = *(const unsigned *)&in->a.w;
}

float planeDistance(const Vec4 *point, const Vec4 *direction, const Vec4 *origin, const Vec4 *normal)
{
    float planeD = -dotXYZ(normal, origin);
    float projection = dotXYZ(normal, point) + planeD;
    float denominator = dotXYZ(normal, direction);
    if (denominator == 0.0f)
        return -1.0f;
    return -(projection / denominator);
}

int insideSampleTriangle()
{
    CollisionWork *work = (CollisionWork *)spriteBuffer;
    return insideTriangle(&work->sample, &work->normal, &work->c, &work->b, &work->a, -800.0f);
}

int insideTriangle(const Vec4 *point, const Vec4 *normal, const Vec4 *c, const Vec4 *b,
                   const Vec4 *a, float threshold)
{
    struct {
        Vec4 edge;
        Vec4 bc;
        float sideAB, sideBC;
        Vec4 offset;
    } w;
    float sideCA;
    Vec4 productCA, productAB;
    subtractPosition(&w.edge, b, a);
    subtractPosition(&w.offset, point, a);
    crossXYZ(&productAB, &w.edge, &w.offset);
    subtractPosition(&w.edge, c, b);
    subtractPosition(&w.offset, point, b);
    crossXYZ(&w.bc, &w.edge, &w.offset);
    subtractPosition(&w.edge, a, c);
    subtractPosition(&w.offset, point, c);
    crossXYZ(&productCA, &w.edge, &w.offset);
    multiplyVector(&productAB, normal, &productAB);
    multiplyVector(&w.bc, normal, &w.bc);
    multiplyVector(&productCA, normal, &productCA);
    w.sideAB = productAB.x + productAB.y + productAB.z;
    w.sideBC = w.bc.x + w.bc.y + w.bc.z;
    sideCA = productCA.x + productCA.y + productCA.z;
    if (w.sideAB - threshold <= 0.0f) return 0;
    if (w.sideBC - threshold <= 0.0f) return 0;
    if (sideCA - threshold <= 0.0f) return 0;
    return 1;
}

int samplePlaneSide(CollisionWork *work)
{
    subtractVector(&work->temp, &work->planeOrigin, &work->start);
    work->projection = dotXYZ(&work->temp, &work->normal);
    if (work->projection < -0.001f)
        return InFrontOfPlane;
    if (work->projection > 0.001f)
        return BehindPlane;
    return OnPlane;
}

int trianglePlaneSide(CollisionWork *work)
{
    traceSubtract(&work->temp, &work->triangle.a, &work->start);
    work->projection = traceDot(&work->temp, &work->triangle.normal);
    if (work->projection < -0.001f)
        return InFrontOfPlane;
    if (work->projection > 0.001f)
        return BehindPlane;
    return OnPlane;
}
