#include "actor_events.h"
#include "effect_render.h"
#include "ground_effects.h"
#include "model_motion.h"
#include "recorded_frame.h"
#include "replay_effects.h"
#include <cassert>

static Actor players[2];
Actor *playerActors[2] = {&players[0], &players[1]};
static ModelLighting *model = &players[1].lighting;
static int calls[2], count;

static Task *observe(int code)
{
    assert(count < 2);
    calls[count++] = code;
    return nullptr;
}

static void position(const Vec4 *p)
{
    assert(p->x == 11 && p->y == -2 && p->z == 305 && p->w == 1);
}

static void endpoint(const Vec4 *p)
{
    assert(p->x == -256 && p->y == -514 && p->z == 0x4385 && p->w == 1);
}

static Task *tracked(int code, Vec4 *p)
{
    assert(p == &recordedPositions[1] && recordedTimers[1] == 300 && recordedEffectId == 1);
    position(p);
    return observe(code);
}

#define AT_POINT(name, code) Task *name(Vec4 *p) { position(p); return observe(code); }
#define ON_MODEL(name, code) Task *name(ModelLighting *m) { assert(m == model); return observe(code); }

AT_POINT(createDeathEffect, 1)
ON_MODEL(startBurning, 2)
AT_POINT(createHitSpark, 11)
AT_POINT(createSinm, 27)
AT_POINT(createKaryu, 30)
AT_POINT(createHandle, 33)
ON_MODEL(createRfsDash, 41)
ON_MODEL(createRfsCharge, 42)
ON_MODEL(createNakSpark, 81)
ON_MODEL(createKimTo, 87)
ON_MODEL(createKWarp, 89)
AT_POINT(createRock, 96)
AT_POINT(endEnchant, 100)

void createCutEffect(Actor *a, ModelLighting *m, unsigned short joint, Vec4 *v, short flags)
{
    assert(a == &players[1] && m == model && joint == 0xff00 && flags == -514);
    float scale = 1.0f / 32767;
    assert(v->x == 11 * scale && v->y == -2 * scale && v->z == 305 * scale && v->w == 1);
    observe(0);
}
Task *createBlowEffect(Vec4 *p, ModelLighting *m)
{
    assert(m == model && p->x == 15);
    return observe(4);
}
Task *createWireEffect(Vec4 *p, Vec4 *r, ModelLighting *m)
{
    assert(m == model && r == &m->rotation && p->x == 10);
    return observe(5);
}
void createItemLight(Vec4 *p) { position(p); observe(6); }
Task *createCharge(int player) { assert(player == 1); return observe(8); }

Task *createGEffect(int n, Vec4 *p, Vec4 *color, Vec4 *second)
{
    position(p);
    assert(n == -256 && color->x == 200 && color->y == 255 && color->z == 240 && color->w == 130);
    assert(second->x == 254 && second->y == 253 && second->z == 133 && second->w == 67);
    return observe(9);
}

Task *createGuardCancel(ActorAttachment *a, ModelLighting *m, short joint, int option)
{
    assert(!a && m == model && joint == -256 && !option);
    return observe(10);
}
Task *createSpecialDamage(ModelLighting *m, short scale, short duration)
{
    assert(m == model && scale == -256 && duration == -514);
    return observe(12);
}

void createExplosion(Vec4 *p) { position(p); observe(20); }
Task *createFuse(ModelLighting *owner, Vec4 *p) { assert(!owner); return tracked(21, p); }
void createSmokeBall(ModelLighting *owner, Vec4 *p) { assert(!owner); tracked(24, p); }
Task *attachSinm(Vec4 *p, ModelLighting *m, int duration, Task **linked)
{
    assert(m == model && duration == -256 && !*linked);
    position(p);
    return observe(28);
}
void createFireBurst(Vec4 *p) { position(p); observe(29); }
Task *createSpout(Vec4 *p, float size, unsigned first, unsigned second)
{
    assert(size == -256 && first == 0xfefd85 && second == 0x438132);
    position(p);
    return observe(31);
}
Task *createPuppet(ModelLighting *m, float *health, short mode)
{
    assert(m == model && health == &players[1].health && mode == -256);
    return observe(32);
}
void queueTrail(const Vec4 *a, const Vec4 *b) { position(a); endpoint(b); observe(34); }
Task *createWrathOfHeaven(ModelLighting *m, short mode, int option)
{
    assert(m == model && mode == -256 && !option);
    return observe(40);
}
Task *createRfsPrayer(ModelLighting *m, int *action)
{
    assert(m == model && action == &players[1].action);
    return observe(43);
}
Task *createAfsPrayer(ModelLighting *m, int *action)
{
    assert(m == model && action == &players[1].action);
    return observe(44);
}
Task *createHadou(Vec4 *p) { return tracked(60, p); }
void createMcGunEffect(Vec4 *p, Vec4 *v, int option)
{
    assert(!option);
    position(p);
    endpoint(v);
    observe(63);
}
void createGunFire(ModelLighting *m, Vec4 *p) { assert(m == model); position(p); observe(80); }
void createGunHit(Vec4 *p) { position(p); observe(82); }
Task *createOfuda(Vec4 *p, Vec4 *v, short mode)
{
    assert(mode == 0x3281);
    endpoint(v);
    return tracked(83, p);
}
Task *createMagicGuard(ModelLighting *m, Vec4 *p, float size)
{
    assert(m == model && size == -256);
    position(p);
    return observe(90);
}
Task *createPoison(ModelLighting *m, int duration)
{
    assert(m == model && duration == -256);
    return observe(91);
}
Task *createArmSpark(ModelLighting *from, ModelLighting *to)
{
    assert(from == model && to == &players[0].lighting);
    assert(recordedEffectId == 255);
    return observe(97);
}
Task *createEnchant(Vec4 *p) { return tracked(98, p); }

int main()
{
    JointPose joints[16] = {};
    joints[10].world.rows[3].x = 10;
    joints[15].world.rows[3].x = 15;
    model->joints = joints;
    int recognized = 0;
    for (int type = 0; type < 256; ++type) {
        for (int i = 0; i < 32; ++i) {
            recordedTimers[i] = 19;
            recordedPositions[i] = {};
        }
        players[1].enrageTime = 0;
        recordedEffectId = 255;
        count = 0;
        LongEffect effect = {(unsigned char)type, 1, {11, -2, 305, -256, -514, 0x4385, 0x3281}};
        playRecordedEffect(&effect);

        bool known = type <= 2 || (type >= 4 && type <= 12) || (type >= 20 && type <= 34) ||
                     (type >= 40 && type <= 44) || (type >= 60 && type <= 63) ||
                     (type >= 80 && type <= 93) || (type >= 96 && type <= 101);
        bool start = type == 21 || type == 24 || type == 60 || type == 83 || type == 97 || type == 98;
        bool move = type == 22 || type == 25 || type == 61 || type == 85 ||
                    type == 92 || type == 93 || type == 99;
        bool stop = type == 23 || type == 26 || type == 62 || type == 84 || type == 86 || type == 101;
        recognized += known;
        if (!known || move || stop || type == 7 || type == 88) {
            assert(!count);
        } else if (type == 97) {
            assert(count == 2 && calls[0] == 97 && calls[1] == 98);
        } else {
            assert(count == 1 && calls[0] == type);
        }
        assert(players[1].enrageTime == (type == 7 ? -256 : 0));
        assert(recordedEffectId == (start ? 1 : type == 87 ? 11 : 255));
        for (int i = 0; i < 32; ++i) {
            int expected = 19;
            if (i == 1)
                expected = start ? 300 : stop ? 0 : 19;
            if (i == 11)
                expected = type == 87 ? 300 : type == 88 ? 0 : 19;
            assert(recordedTimers[i] == expected);
            if (i == 1 && (start || move))
                position(&recordedPositions[i]);
            else
                assert(!recordedPositions[i].x && !recordedPositions[i].w);
        }
    }
    assert(recognized == 56);
    LongEffect charge = {8, 2};
    playRecordedEffect(&charge);
    assert(!count);
}
