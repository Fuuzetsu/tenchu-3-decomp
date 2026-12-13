#include "item_actions.h"
#include "math_api.h"
#include "stage_collision.h"
#include "stage_maps.h"
#include "terrain.h"

// Keep the largest push in each direction so adjacent faces don't
// displace the item multiple times along the same axis.
#define PUSH_FROM_FACE(depthValue)                                           \
    addPosition(&s.sum, &s.faceNormal);                                      \
    s.hasNormal = 1;                                                         \
    s.depth = (depthValue);                                                  \
    if (s.minDepth > s.depth)                                                \
        s.minDepth = s.depth;                                                \
    scaleXYZ(&s.push, &s.faceNormal, s.depth);                               \
    if (s.minX > s.push.x)                                                   \
        s.minX = s.push.x;                                                   \
    else if (s.push.x > s.maxX)                                              \
        s.maxX = s.push.x;                                                   \
    if (s.minZ > s.push.z)                                                   \
        s.minZ = s.push.z;                                                   \
    else if (s.push.z > s.maxZ)                                              \
        s.maxZ = s.push.z

int moveWorldItem(WorldItem *item, const Vec4 *delta, Vec4 *out, Vec4 *normal,
                  float offset, short *flags)
{
    struct {
        float limit;
        int finished;
        Vec4 edge, edgeNormal;
        float offset;
        int edges;
        float adjustZ, adjustX;
        StageHit *nearby;
        Vec4 sample;
        float minZ, minY, depth;
        int result;
        float height;
        int skipList;
        Vec4 faceNormal, step, push, sum;
        int count;
        float maxX, reach, minX;
        int resolve;
        CollisionResult hit;
        StageHit list[16];
        int listAlignment;
        float maxY;
        int i;
        float maxZ, minDepth;
        int hasNormal;
    } s;
    s.result = 0;
    s.minDepth = 0.0f;
    s.hasNormal = 0;
    s.skipList = 0;
    s.minX = s.minZ = s.maxY = s.minY = s.maxX = s.maxZ = 0.0f;
    copyVector(&s.step, delta);
    s.step.y += offset;
    copyVector(out, &item->position);
    item->position.y -= 10.0f;
    zeroVector(&s.sum);
    s.reach = squareRoot(s.step.x * s.step.x + s.step.z * s.step.z) + item->radius;
    // The retail store is only 16 bits wide and cannot clear these high bits.
    *flags &= ~0x60000;
    if (collectStageHits(item, &s.step, &s.hit, 0x60000, 0, s.list, 16, &s.count)) {
        if (s.hit.count) {
            faceNormal(&s.faceNormal, &s.hit.face);
            if (s.hit.face.flags & 0x20000) {
                if (s.hit.face.flags & 0x400000)
                    item->flags |= ItemOnSpecialFloor;
                if (s.faceNormal.y > -0.7f) {
                    addPosition(&s.sum, &s.faceNormal);
                    s.hasNormal = 1;
                    s.skipList = 1;
                }
                out->y = s.hit.point.y - offset;
                s.step.y = 0.0f;
                s.result |= ItemHitFloor;
            } else {
                if (s.hit.face.flags & 0x400000)
                    item->flags |= ItemOnSpecialWall;
                if (s.faceNormal.y > 0.1f) {
                    s.step.y = 0.0f;
                    s.sum.y += 1.0f;
                    s.result |= ItemHitCeiling;
                } else {
                    PUSH_FROM_FACE(s.reach - s.hit.distance);
                    s.result |= ItemHitWall;
                }
            }
        }
        if (!s.skipList) {
            for (s.i = 0; s.i < s.count; ++s.i) {
                s.nearby = &s.list[s.i];
                if (item->radius > s.nearby->distance) {
                    getTriangleFace(&s.hit.normalFace, s.nearby->triangle);
                    faceNormal(&s.faceNormal, &s.hit.normalFace);
                    if (s.hit.normalFace.flags & 0x20000) {
                        if (s.hit.normalFace.flags & 0x400000)
                            item->flags |= ItemOnSpecialFloor;
                        if (s.faceNormal.y > -0.7f) {
                            addPosition(&s.sum, &s.faceNormal);
                            s.hasNormal = 1;
                        }
                        out->y = s.nearby->point.y - offset;
                        s.step.y = 0.0f;
                        s.result |= ItemHitFloor;
                    } else if (s.hit.normalFace.flags & 0x40000) {
                        if (s.hit.normalFace.flags & 0x400000)
                            item->flags |= ItemOnSpecialWall;
                        s.resolve = 1;
                        if (s.faceNormal.y > 0.1f && 0.0f > s.step.y) {
                            s.step.y = 1.0f;
                            s.sum.y += 1.0f;
                            s.result |= ItemHitCeiling;
                            s.resolve = 0;
                        }
                        if (s.resolve) {
                            // The explicit cast preserves the VC7.1 load order.
                            PUSH_FROM_FACE(s.reach - (float)s.nearby->distance);
                            if ((s.step.x > 0.0f && 0.0f > s.faceNormal.x) ||
                                (0.0f > s.step.x && s.faceNormal.x > 0.0f))
                                s.result |= ItemHitWall;
                            if ((s.step.z > 0.0f && 0.0f > s.faceNormal.z) ||
                                (0.0f > s.step.z && s.faceNormal.z > 0.0f))
                                s.result |= ItemHitWall;
                        }
                    }
                }
            }
        }
    }
    if (s.result & (ItemHitWall | ItemHitCeiling)) {
        s.adjustX = s.minX + s.maxX;
        s.step.x += s.adjustX;
        s.adjustZ = s.minZ + s.maxZ;
        s.step.z += s.adjustZ;
    }
    vectorToApi((ApiVector3 *)&s.sample, &item->position);
    if (s.result & ItemHitFloor)
        s.sample.y = FLOAT_COMPONENT(out->y);
    s.finished = 0;
#define SWEEP_X
    if (0.0f > s.step.x) {
#define NEGATIVE_TRAVEL
#include "item_edge.inl"
#undef NEGATIVE_TRAVEL
    } else {
#include "item_edge.inl"
    }
#undef SWEEP_X
    s.finished = 0;
    s.sample.x = item->position.x + s.step.x;
    if (0.0f > s.step.z) {
#define NEGATIVE_TRAVEL
#include "item_edge.inl"
#undef NEGATIVE_TRAVEL
    } else {
#include "item_edge.inl"
    }
    if (!(s.result & ItemHitFloor))
        s.step.y -= offset;
    addPosition(out, &s.step);
    out->w = 1.0f;
    copyVector(&s.sample, out);
    s.sample.y += offset;
    if (checkItemFloor(&s.sample, &s.height)) {
        out->y = s.height - offset;
        s.result |= ItemHitFloor;
    }
    if (s.result & ItemHitFloor)
        item->flags &= ~ItemOnSpecialWall;
    if (s.hasNormal)
        normalizeIntoXYZ(normal, &s.sum);
    return s.result;
}
