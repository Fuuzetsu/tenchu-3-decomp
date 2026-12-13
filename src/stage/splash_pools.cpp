#include "cut_quad.h"
#include "screen.h"
#include "stage_splash.h"
#include "tracked_effects.h"

void initSplashPools(int count, SplashPool *pools)
{
    int source, drop;
    for (source = 0; source < count; ++source) {
        pools[source].delay = 0;
        for (drop = 0; drop < 8; ++drop)
            pools[source].life[drop] = 0;
    }
}

#define STYLE styles[sites[source].style]

void updateSplashPools(int count, SplashPool *pools, SplashSite *sites, SplashStyle *styles)
{
    int source, drop;
    float driftSpeed, angle;
    for (source = 0; source < count; ++source) {
        ++pools[source].delay;
        if (pools[source].delay > STYLE.interval) {
            pools[source].delay = 0;
            for (drop = 0; drop < STYLE.slots; ++drop) {
                if (!pools[source].life[drop]) {
                    pools[source].life[drop] = STYLE.lifetime;
                    copyVector(&pools[source].position[drop], &sites[source].position);
                    if (STYLE.scatter) {
                        pools[source].position[drop].x += float(-STYLE.scatter) + randomBelow(STYLE.scatter * 2);
                        pools[source].position[drop].z += float(-STYLE.scatter) + randomBelow(STYLE.scatter * 2);
                    }
                    if (sites[source].direction) {
                        angle = (sites[source].direction - 1) * 0.7853982f;
                        driftSpeed = STYLE.speed * 0.1f + randomBelow(STYLE.variation) * 0.1f;
                        pools[source].velocity[drop].x = sine(angle) * driftSpeed;
                        pools[source].velocity[drop].y = 0;
                        pools[source].velocity[drop].z = cosine(angle) * driftSpeed;
                        pools[source].velocity[drop].w = 1;
                    } else {
                        pools[source].velocity[drop].x = 0;
                        pools[source].velocity[drop].y = 0;
                        pools[source].velocity[drop].z = 0;
                        pools[source].velocity[drop].w = 1;
                    }
                    pools[source].tile[drop] = (unsigned char)randomBelow(4);
                    break;
                }
            }
        }
        for (drop = 0; drop < STYLE.slots; ++drop) {
            if (pools[source].life[drop]) {
                --pools[source].life[drop];
                addVector(&pools[source].position[drop], &pools[source].position[drop], &pools[source].velocity[drop]);
            }
        }
    }
}

void drawSplashPools(int count, SplashPool *pools, SplashSite *sites, SplashStyle *styles)
{
    if (!(gameFlags & SplitScreen)) {
        effectViewIndex = 0;
        renderSplashPools(0, count, pools, sites, styles);
    } else {
        effectViewIndex = 0;
        renderSplashPools(1, count, pools, sites, styles);
        effectViewIndex = 1;
        renderSplashPools(2, count, pools, sites, styles);
    }
}

#define SPLASH_COLOR(alpha) \
    ((unsigned((unsigned char)((alpha) * 1.5f)) << 24) | ((STYLE.color & 0xff0000) >> 16) | \
     (STYLE.color & 0xff00) | ((STYLE.color & 255) << 16))

void renderSplashPools(int screen, int count, SplashPool *pools, SplashSite *sites, SplashStyle *styles)
{
    ApiMatrix view, world;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    v[0].y = v[1].y = v[2].y = v[3].y = 0;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 223.5f / 256;
    for (int source = 0; source < count; ++source) {
        for (int drop = 0; drop < STYLE.slots; ++drop) {
            if (pools[source].life[drop]) {
                v[0].u = v[2].u = (pools[source].tile[drop] * 32 + 0.5f) / 256;
                v[1].u = v[3].u = v[0].u + 31.0f / 256;
                float size = STYLE.radius + STYLE.growth * (STYLE.lifetime - pools[source].life[drop]);
                world.rows[3].x = FLOAT_COMPONENT(pools[source].position[drop].x);
                world.rows[3].y = -pools[source].position[drop].y;
                world.rows[3].z = FLOAT_COMPONENT(pools[source].position[drop].z);
                v[0].x = -size;
                v[1].x = FLOAT_COMPONENT(size);
                v[2].x = -size;
                v[3].x = FLOAT_COMPONENT(size);
                v[0].z = -size;
                v[1].z = -size;
                v[2].z = FLOAT_COMPONENT(size);
                v[3].z = FLOAT_COMPONENT(size);
                int threshold = STYLE.lifetime - 8;
                if (pools[source].life[drop] > threshold) {
                    int increment = threshold / 8;
                    threshold = 8 - (pools[source].life[drop] - threshold);
                    v[0].color = SPLASH_COLOR(threshold * increment);
                } else
                    v[0].color = SPLASH_COLOR(pools[source].life[drop]);
                v[1].color = v[2].color = v[3].color = v[0].color;
                point = ApiVector4(0, 0, 0, 1);
                SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 6);
            }
        }
    }
}
