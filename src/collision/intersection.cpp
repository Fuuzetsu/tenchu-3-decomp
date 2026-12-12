#include "stage_collision.h"
#include "linkage.h"

DATA_SECTION Vec4 lineIntersection = {};
DATA_SECTION Vec4 normalIntersection = {};
DATA_SECTION float lineTravel = 0;
DATA_SECTION float normalTravel = 0;
DATA_SECTION int lineIncluded = 0;
DATA_SECTION int normalIncluded = 0;

// BOH stores the plane constant in B.w and the squared normal length
// in C.w. Keep the explicit products and sums for both projections.
void intersectTriangle(float threshold, const Vec4 *start, const Vec4 *a, const Vec4 *b,
                       const Vec4 *c, const Vec4 *normal, const Vec4 *direction)
{
    Vec4 numerator, product;
    float sum, quotient;
    float unusedDot;  // The retail frame reserves one additional word.
    (void)unusedDot;
    multiplyVector(&product, normal, start);
    sum = product.x + product.y + product.z + b->w;
    quotient = sum / c->w;
    product.x = sum;
    normalTravel = -1.0f * quotient;
    normalIntersection.x = normal->x * normalTravel;
    normalIntersection.y = normal->y * normalTravel;
    normalIntersection.z = normal->z * normalTravel;
    copyVector(&numerator, &product);
    product.x = sum;
    addVector(&normalIntersection, &normalIntersection, start);

    multiplyVector(&product, normal, direction);
    lineTravel = -1.0f;
    sum = product.x + product.y + product.z;
    product.x = sum;
    if (sum != 0.0f) {
        quotient = numerator.x / product.x;
        lineTravel = -1.0f * quotient;
    }
    lineIntersection.x = direction->x * lineTravel;
    lineIntersection.y = direction->y * lineTravel;
    lineIntersection.z = direction->z * lineTravel;
    addVector(&lineIntersection, &lineIntersection, start);
    lineIncluded = insideTriangle(&normalIntersection, normal, c, b, a, threshold);
    normalIncluded = lineIncluded;
    lineIncluded = insideTriangle(&lineIntersection, normal, c, b, a, threshold);
}

void readIntersections(CollisionWork *work, Vec4 *line, Vec4 *normal)
{
    int hitNormal = normalIncluded;
    int alongLine = lineIncluded;
    float normalDepth = normalTravel;
    float lineDistance = lineTravel;
    copyVector(normal, &normalIntersection);
    copyVector(line, &lineIntersection);
    work->lineInside = alongLine;
    work->normalInside = hitNormal;
    work->lineDistance = lineDistance;
    work->normalDistance = normalDepth;
}

void saveIntersections(CollisionWork *work)
{
    int unused = 0;
    if (work->lineInside && work->lineDistance > 0.0f && work->lineDistance <= work->length &&
        (!work->lineHits || work->lineDistance < work->candidate[0].distance)) {
        copyVector(&work->candidate[0].point, &work->linePoint);
        work->candidate[0].distance = work->lineDistance;
        work->candidate[0].index = work->index;
        work->candidate[0].triangle = work->source;
        ++work->lineHits;
    }
    if (work->normalInside && work->normalDistance > 0.0f && work->normalDistance <= work->length &&
        (!work->normalHits || work->normalDistance < work->candidate[1].distance)) {
        copyVector(&work->candidate[1].point, &work->normalPoint);
        work->candidate[1].distance = work->normalDistance;
        work->candidate[1].index = work->index;
        work->candidate[1].triangle = work->source;
        ++work->normalHits;
    }
}

void writeIntersections(CollisionResult *out, const CollisionWork *work)
{
    if (work->best[0].triangle) {
        copyVector(&out->point, &work->best[0].point);
        out->distance = work->best[0].distance;
        makeCollisionFace(&out->face, work->best[0].triangle);
        out->count = 1;
        out->triangleIndex = work->best[0].index;
    } else {
        out->count = 0;
    }
    if (work->best[1].triangle) {
        copyVector(&out->normalPoint, &work->best[1].point);
        out->normalDistance = work->best[1].distance;
        makeCollisionFace(&out->normalFace, work->best[1].triangle);
        out->normalCount = 1;
    } else {
        out->normalCount = 0;
    }
}
