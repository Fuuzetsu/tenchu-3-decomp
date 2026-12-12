#include "skill_demo.h"
#include "effect_render.h"
#include "effect_vertices.h"

enum { SmokeCount = 50 };
struct SkillSmoke : Task {
    SkillDisplay *display;
    float y[SmokeCount], radius[SmokeCount], growth[SmokeCount], size[SmokeCount];
    unsigned char alpha[SmokeCount];
    float velocity[SmokeCount], angle[SmokeCount], spin[SmokeCount];
    short delay[SmokeCount], phase[SmokeCount];
};

void updateSkillSmoke(void *task);
void drawSkillSmoke(void *task);
void submitSmokePuff(SkillSmoke *spray, int index);

Task *createSkillSmoke(SkillDisplay *display)
{
    SkillSmoke *spray = (SkillSmoke *)createTask(updateSkillSmoke, 23000, sizeof(SkillSmoke), "SSDsm");
    int i;
    if (spray) {
        spray->alternate = drawSkillSmoke;
        spray->group = 3;
        spray->display = display;
        for (i = 0; i < SmokeCount; ++i) {
            spray->angle[i] = 0.0f;
            spray->phase[i] = 0;
        }
    }
    return spray;
}

void updateSkillSmoke(void *task)
{
    SkillSmoke *spray = (SkillSmoke *)task;
    SkillDisplay *sequence = spray->display;
    short cutoff = demoHold[DEMO_RATE] + demoFade[DEMO_RATE];
    int n;
    if ((stageSignals & EndStage) || sequence->reveal) {
        destroyTask((Task *)task);
        return;
    }
    for (n = 0; n < SmokeCount; ++n) {
        switch (spray->phase[n]) {
        case 0:
            spray->angle[n] = (randomUnit() + -0.5f) * 6.28318531f;
            spray->y[n] = (randomUnit() + -0.5f) * 50.0f;
            spray->radius[n] = randomUnit() * 40.0f;
            spray->spin[n] = -0.78539816f;
            spray->velocity[n] = randomUnit() * -10.0f - 1.0f;
            spray->growth[n] = randomUnit() * 5.0f + 0.2f;
            spray->size[n] = randomUnit() * 20.0f + 20.0f;
            // The game re-rolls this delay each tick until it draws zero.
            spray->delay[n] = randomBelow(30);
            spray->alpha[n] = 120 - spray->delay[n];
            if (!spray->delay[n]) {
                spray->delay[n] = 60;
                ++spray->phase[n];
            } else {
                --spray->delay[n];
            }
            break;
        case 1:
            spray->spin[n] *= 0.94f;
            spray->velocity[n] *= 0.98f;
            spray->growth[n] *= 0.99f;
            spray->angle[n] = wrapAngle(spray->angle[n] + spray->spin[n]);
            spray->y[n] += spray->velocity[n];
            spray->radius[n] += spray->growth[n];
            if (spray->delay[n])
                --spray->delay[n];
            else if (spray->alpha[n] >= 1)
                spray->alpha[n] -= 1;
            spray->size[n] += 2.0f;
            break;
        }
    }
    drawSkillSmoke(task);
}

void drawSkillSmoke(void *task)
{
    SkillSmoke *spray = (SkillSmoke *)task;
    int i;
    for (i = 0; i < SmokeCount; i += 3) {
        if (spray->phase[i] && spray->alpha[i])
            submitSmokePuff(spray, i);
    }
}

void submitSmokePuff(SkillSmoke *spray, int index)
{
    SkillDisplay *show = spray->display;
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    float sinAngle, cosAngle, height, range;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1.0f;
    sinAngle = sine(spray->angle[index]);
    cosAngle = cosine(spray->angle[index]);
    height = spray->y[index];
    range = spray->radius[index];
    world.rows[3].x = sinAngle * range + show->position.x;
    world.rows[3].y = -(height + show->position.y);
    world.rows[3].z = cosAngle * range + show->position.z;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    if (rejectEffect(0, center))
        return;
    v[0].x = -spray->size[index];
    v[0].y = -spray->size[index];
    v[1].x = spray->size[index];
    v[1].y = -spray->size[index];
    v[2].x = -spray->size[index];
    v[2].y = spray->size[index];
    v[3].x = spray->size[index];
    v[3].y = spray->size[index];
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
    v[0].u = v[2].u = 0.5f / 256.0f;
    v[1].u = v[3].u = 31.5f / 256.0f;
    v[0].v = v[1].v = 224.5f / 256.0f;
    v[2].v = v[3].v = 255.5f / 256.0f;
    v[0].color = v[1].color = v[2].color = v[3].color =
        ((unsigned)(spray->alpha[index] / 3 * 2) << 24) | 0x252d2d;
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    appendEffectFloat(center.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(v, APPEND_WORLD_VERTEX);
    endEffect();
}
