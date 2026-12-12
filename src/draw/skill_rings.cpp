#include "skill_demo.h"
#include "effect_render.h"
#include "effect_vertices.h"

struct SkillDisc : Task {
    SkillDisplay *display;
    float radius;
    unsigned char alpha, unknown29;
    short growth, phase;
};

enum { RingSegments = 32 };
struct SkillRing : Task {
    SkillDisplay *display;
    float wave[RingSegments];
    float radius;
    unsigned char red, green, alpha, unknownAB;
    float angle, spin;
    short growth, phase;
};

void updateSkillDisc(void *task);
void drawSkillDisc(void *task);
void submitSkillDisc(SkillDisc *disc);
void updateSkillRing(void *task);
void drawSkillRing(void *task);
void submitSkillRing(SkillRing *ring);

Task *createSkillDisc(SkillDisplay *display)
{
    SkillDisc *disc = (SkillDisc *)createTask(updateSkillDisc, 23000, sizeof(SkillDisc), "SSDen");
    if (disc) {
        disc->alternate = drawSkillDisc;
        disc->group = 3;
        disc->display = display;
        disc->phase = 0;
    }
    return disc;
}

void updateSkillDisc(void *task)
{
    SkillDisc *seal = (SkillDisc *)task;
    SkillDisplay *show = seal->display;
    if ((stageSignals & EndStage) || show->reveal) {
        destroyTask((Task *)task);
        return;
    }
    switch (seal->phase) {
    case 0:
        seal->radius = 50.0f;
        seal->alpha = 160;
        seal->growth = 14;
        ++seal->phase;
        break;
    case 1:
        if (seal->growth) {
            --seal->growth;
            seal->radius += 8.0f;
        }
        break;
    }
    drawSkillDisc(task);
}

void drawSkillDisc(void *task)
{
    SkillDisc *disc = (SkillDisc *)task;
    if (!disc->phase)
        return;
    submitSkillDisc(disc);
}

void submitSkillDisc(SkillDisc *disc)
{
    SkillDisplay *show = disc->display;
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    world.rows[3].x = show->position.x;
    world.rows[3].y = -show->position.y;
    world.rows[3].z = show->position.z;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    if (rejectEffect(0, center))
        return;

    v[0].x = -disc->radius;
    v[0].z = -disc->radius;
    v[1].x = disc->radius;
    v[1].z = -disc->radius;
    v[2].x = -disc->radius;
    v[2].z = disc->radius;
    v[3].x = disc->radius;
    v[3].z = disc->radius;
    v[0].y = v[1].y = v[2].y = v[3].y = 1.0f;
    v[0].u = 0.625f;
    v[0].v = 0.75f;
    v[1].u = 0.75f;
    v[1].v = 0.75f;
    v[2].u = 0.625f;
    v[2].v = 0.875f;
    v[3].u = 0.75f;
    v[3].v = 0.875f;
    v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)disc->alpha << 24) | 0x706860;

    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    appendEffectFloat(center.z);
    appendEffectWord(2);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(v, APPEND_WORLD_VERTEX);
    endEffect();
}

Task *createSkillRing(SkillDisplay *display, float spin)
{
    SkillRing *ring = (SkillRing *)createTask(updateSkillRing, 23000, sizeof(SkillRing), "SSDfl");
    if (ring) {
        ring->alternate = drawSkillRing;
        ring->group = 3;
        ring->display = display;
        ring->angle = 0.0f;
        ring->spin = spin;
        ring->phase = 0;
    }
    return ring;
}

void updateSkillRing(void *task)
{
    SkillRing *strip = (SkillRing *)task;
    SkillDisplay *sequence = strip->display;
    int slice;
    if ((stageSignals & EndStage) || sequence->reveal) {
        destroyTask((Task *)task);
        return;
    }
    switch (strip->phase) {
    case 0:
        for (slice = 0; slice < RingSegments; ++slice)
            strip->wave[slice] = sine(wrapAngle((slice - sequence->frame / 2) / 3.14159265f)) * 50.0f - 120.0f;
        strip->radius = 30.0f;
        strip->alpha = 100;
        strip->red = randomBelow(30) + 100;
        strip->green = randomBelow(30) + 100;
        strip->angle = 0.0f;
        strip->growth = 14;
        ++strip->phase;
        break;
    case 1:
        for (slice = 0; slice < RingSegments; ++slice)
            strip->wave[slice] = sine(wrapAngle((slice - sequence->frame / 2) / 3.14159265f)) * 30.0f - 100.0f;
        if (strip->growth) {
            --strip->growth;
            strip->radius += 5.0f;
        }
        if (sequence->frame < 70 && strip->alpha >= 5)
            strip->alpha -= 5;
        strip->red = randomBelow(30) + 100;
        strip->green = randomBelow(30) + 100;
        strip->angle = wrapAngle(strip->angle + strip->spin);
        break;
    }
    drawSkillRing(task);
}

void drawSkillRing(void *task)
{
    SkillRing *ring = (SkillRing *)task;
    if (!ring->phase)
        return;
    submitSkillRing(ring);
}

void submitSkillRing(SkillRing *ring)
{
    SkillDisplay *show = ring->display;
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    int i;
    TexturedPoint vertex;
    effectView(0, &view);
    apiIdentity(&world);
    world.rows[3].x = show->position.x;
    world.rows[3].y = -show->position.y;
    world.rows[3].z = show->position.z;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS((drawTextureMesh<TriangleStrip, BlendOne>)));
    appendEffectFloat(center.z);
    appendEffectWord(2);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);

    // Pair a colored base vertex with a transparent, moving rim.
#define ANGLE wrapAngle((i / 2) * 6.28318531f / RingSegments + ring->angle)
#define WAVE ring->wave[(i / 2) % RingSegments]
    for (i = 0; i < 2 * (RingSegments + 1); ++i) {
        if (i % 2 == 0) {
            vertex.x = sine(ANGLE) * ring->radius;
            vertex.z = cosine(ANGLE) * ring->radius;
            vertex.y = 0.0f;
        } else {
            vertex.x = sine(ANGLE) * ring->radius * (WAVE / -350.0f + 1.0f);
            vertex.z = cosine(ANGLE) * ring->radius * (WAVE / -350.0f + 1.0f);
            vertex.y = -WAVE;
        }
        vertex.u = ((i / 2) % 2 * 31 + 192 + 0.5f) / 256.0f;
        vertex.v = (127 - (i % 2) * 63 + 0.5f) / 256.0f;
        if (i % 2 == 0)
            vertex.color = ((unsigned)ring->alpha << 24) | 0x70 | (ring->green << 8) | (ring->red << 16);
        else
            vertex.color = (ring->green << 8) | 0x70 | (ring->red << 16);
        appendEffectPosition(vertex.x, vertex.y, vertex.z);
        appendEffectWord(vertex.color);
        appendEffectUV(vertex.u, vertex.v);
    }
#undef ANGLE
#undef WAVE
    appendEffectWord(i);
    endEffect();
}
