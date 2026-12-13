#include "firework_quad.h"

int renderFirework(Firework *firework, int mode, TexturedPacket *tiles)
{
    int count = 0, nViews = 1;
    float factor = 1.0f;
    ApiMatrix cameraMatrix, inverse;
    ApiVector4 origin;
    TexturedPoint points[4];
    if (gameFlags & SplitScreen)
        nViews = 2;
    points[0].z = points[1].z = points[2].z = points[3].z = 0;
    FIREWORK_TILE(points);
    for (int screen = 0; screen < nViews; ++screen) {
        effectView(screen, &cameraMatrix);
        apiInverse(&inverse, 0, &cameraMatrix);
        FireworkSpark *spark = (FireworkSpark *)firework->particles;
        if (mode & 1) {
            firework->angle += 0.02617994f;
            firework->size *= firework->scale;
            firework->alpha *= firework->fade;
            WRAP_FIREWORK_ANGLE(firework->angle);
            firework->position.y += spark->age * 0.2383f;
        }
        FIREWORK_CORNERS(firework->position, firework->size * 2.0f, firework->angle);
        points[0].color = points[1].color = points[2].color = points[3].color =
            ((truncateFloat(firework->alpha) & 255) << 24) | 0x808080;
        FIREWORK_GLOW()

        int unused = 0;
        Vec4 colors[2];
        for (int i = 0; i < firework->count; ++i) {
            switch (spark->phase) {
            case 1:
                Vec4 ends[2];
                int previous;
                float t;
                sparkPosition(&ends[0], &spark->position, &spark->velocity, 0.3283f, 0.97f, (float)spark->age);
                previous = spark->age - 10;
                if (previous < 0)
                    previous = 0;
                sparkPosition(&ends[1], &spark->position, &spark->velocity, 0.3283f, 0.97f, (float)previous);
                t = FLOAT_COMPONENT(spark->progress);
                if (0.5f > t) {
                    interpolateVector(&colors[0], &firework->startColor, &firework->midColor, t);
                    t *= 2.0f;
                } else {
                    t = (t - 0.5f) * 2.0f;
                    interpolateVector(&colors[0], &firework->midColor, &firework->endColor, t);
                }
                t = spark->progress - spark->rate * 10.0f;
                if (0.5f > t) {
                    t *= 2.0f;
                    interpolateVector(&colors[1], &firework->startColor, &firework->midColor, t);
                } else {
                    t = (t - 0.5f) * 2.0f;
                    interpolateVector(&colors[1], &firework->midColor, &firework->endColor, t);
                }
                ends[0].w = 10.0f;
                ends[1].w = 8.0f;
                colors[1].w = 0.0f;
                if (mode & 1) {
                    ++spark->age;
                    spark->progress += spark->rate;
                }
                drawSparkStreak(0, ends, colors, 0);
                if (1.0f > spark->progress)
                    ++count;
                else
                    ++spark->phase;
            }
            ++spark;
        }
        scaleXYZInPlace(&colors[0], 1.0f / 256);
        scaleXYZInPlace(&colors[0], colors[0].w * 0.5f);
        colors[0].w = 1.0f;
        addDynamicLight(&firework->position, &colors[0], 2500.0f, 1, 0);
        mode &= ~1;
    }
    return count;
}
