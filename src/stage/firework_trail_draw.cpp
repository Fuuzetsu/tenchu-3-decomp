#include "explosion.h"
#include "firework_quad.h"

int renderFireworkTrail(Firework *trail, int mode, TexturedPacket *tiles)
{
    int count = 0, nViews = 1;
    float weight = 1.0f;
    // Unlike the burst, the trail takes its particle cursor outside the view loop.
    FireworkPuff *puff = (FireworkPuff *)trail->particles;
    ApiMatrix cameraMatrix, inverse;
    ApiVector4 origin;
    TexturedPoint points[4];
    if (gameFlags & SplitScreen)
        nViews = 2;
    points[0].z = points[1].z = points[2].z = points[3].z = 0;
    for (int screen = 0; screen < nViews; ++screen) {
        effectView(effectViewIndex, &cameraMatrix);
        apiInverse(&inverse, 0, &cameraMatrix);
        Vec4 ends[2], colors[2];
        if (trail->duration) {
            FIREWORK_TILE(points);
            if (mode & 1) {
                trail->angle += 0.13962634f;
                WRAP_FIREWORK_ANGLE(trail->angle);
                addVectorInPlace(&trail->position, &trail->velocity);
                ++trail->age;
                if (trail->age > 16)
                    addVectorInPlace(&trail->trailEnd, &trail->velocity);
                else
                    trail->size *= trail->scale;
                trail->velocity.y += 0.2383f;
                trail->startColor.w *= 0.99999f;
            }
            FIREWORK_CORNERS(trail->position, trail->size * 3.0f, trail->angle);
            points[0].color = points[1].color = points[2].color = points[3].color =
                ((unsigned char)trail->startColor.w << 24) | ((unsigned char)trail->startColor.x << 16) |
                ((unsigned char)trail->startColor.y << 8) | (unsigned char)trail->startColor.z;
            FIREWORK_GLOW()

            copyVector(&ends[0], &trail->position);
            copyVector(&ends[1], &trail->trailEnd);
            copyVector(&colors[0], &trail->startColor);
            copyVector(&colors[1], &trail->startColor);
            ends[0].w = 20.0f;
            ends[1].w = 1.0f;
            colors[1].w = 0.0f;
            drawSparkStreak(0, ends, colors, 0);
        }

        int unused = 0;
        points[0].u = 0.5f / 256; points[0].v = 224.5f / 256;
        points[1].u = 31.5f / 256; points[1].v = 224.5f / 256;
        points[2].u = 0.5f / 256; points[2].v = 255.5f / 256;
        points[3].u = 31.5f / 256; points[3].v = 255.5f / 256;
        for (int i = 0; i < trail->count; ++i) {
            switch (puff->phase) {
            case 0:
                ++count;
                break;
            case 1:
                if (mode & 1) {
                    puff->angle += randomUnit() * 4.5f * 0.017453292f;
                    WRAP_FIREWORK_ANGLE(puff->angle);
                    puff->position.y -= 0.217f;
                    puff->size *= 1.0459f;
                    puff->alpha *= 0.9767f;
                    puff->life -= 1.0f;
                }
                FIREWORK_CORNERS(puff->position, puff->size * 2.0f, puff->angle);
                points[0].color = points[1].color = points[2].color = points[3].color =
                    ((truncateFloat(puff->alpha) & 0xfe) << 23) | 0x707070;
                origin = ApiVector4(0, 0, 0, 1);
                QUEUE_EFFECT_QUAD(screen, inverse, cameraMatrix, origin, points,
                                  drawTextureQuad<InverseSourceAlpha>, 6, continue);
                if (puff->life > 1.0f)
                    ++count;
                else
                    ++puff->phase;
            }
            ++puff;
        }
        scaleXYZInPlace(&colors[0], 1.0f / 256);
        scaleXYZInPlace(&colors[0], colors[0].w * 0.3f);
        colors[0].w = 1.0f;
        addDynamicLight(&trail->position, &colors[0], 1000.0f, 1, 0);
        mode &= ~1;
    }
    return count;
}
