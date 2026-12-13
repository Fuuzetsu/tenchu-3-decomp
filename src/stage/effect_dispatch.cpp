#include "actor_events.h"
#include "effect_render.h"
#include "ground_effects.h"
#include "linkage.h"
#include "recorded_frame.h"
#include "replay_effects.h"

// Several tasks keep a pointer to a position that later packets can move.
DATA_SECTION Vec4 recordedPositions[32] = {};

#define START_TRACKED_EFFECT()                                                   \
    recordedEffectId = effect->option;                                           \
    recordedTimers[effect->option] = 300;                                        \
    unpackEffectPosition(&recordedPositions[effect->option], effect->value)

void playRecordedEffect(LongEffect *effect)
{
    switch (effect->type) {
    case 0: {
        Actor *actor = effectActor(effect->option);
        Vec4 axis;
        unpackEffectDirection(&axis, effect->value);
        createCutEffect(actor, &actor->lighting, effect->value[3], &axis, effect->value[4]);
        break;
    }
    case 1: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createDeathEffect(&position);
        break;
    }
    case 2: {
        Actor *actor = effectActor(effect->option);
        startBurning(&actor->lighting);
        break;
    }
    case 4: {
        Actor *target = effectActor(effect->option);
        Vec4 location;
        jointPosition(&location, &target->lighting, 15);
        createBlowEffect(&location, &target->lighting);
        break;
    }
    case 5: {
        Actor *target = effectActor(effect->option);
        Vec4 location;
        jointPosition(&location, &target->lighting, 10);
        createWireEffect(&location, &target->lighting.rotation, &target->lighting);
        break;
    }
    case 6: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createItemLight(&position);
        break;
    }
    case 7: {
        Actor *actor = effectActor(effect->option);
        actor->timer55a = effect->value[3];
        break;
    }
    case 8:
        if (effect->option < 2)
            createCharge(effect->option);
        break;
    case 9: {
        unsigned char *bytes = (unsigned char *)&effect->value[4];
        Vec4 color, second, location;
        color.x = 200;
        color.y = 255;
        color.z = 240;
        color.w = 130;
        second.x = bytes[0];
        second.y = bytes[1];
        second.z = bytes[2];
        second.w = bytes[3];
        unpackEffectPosition(&location, effect->value);
        createGEffect(effect->value[3], &location, &color, &second);
        break;
    }
    case 10: {
        Actor *actor = effectActor(effect->option);
        createGuardCancel(0, &actor->lighting, effect->value[3], 0);
        break;
    }
    case 11: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createHitSpark(&position);
        break;
    }
    case 12: {
        Actor *actor = effectActor(effect->option);
        createSpecialDamage(&actor->lighting, effect->value[3], effect->value[4]);
        break;
    }

    case 20: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createExplosion(&position);
        break;
    }
    case 21:
        START_TRACKED_EFFECT();
        createFuse(0, &recordedPositions[effect->option]);
        break;
    case 22:
        unpackEffectPosition(&recordedPositions[effect->option], effect->value);
        break;
    case 23:
        recordedTimers[effect->option] = 0;
        break;
    case 24:
        START_TRACKED_EFFECT();
        createSmokeBall(0, &recordedPositions[effect->option]);
        break;
    case 25:
        unpackEffectPosition(&recordedPositions[effect->option], effect->value);
        break;
    case 26:
        recordedTimers[effect->option] = 0;
        break;
    case 27: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createSinm(&position);
        break;
    }
    case 28: {
        Actor *owner = effectActor(effect->option);
        Task *active = 0;
        Vec4 center;
        unpackEffectPosition(&center, effect->value);
        attachSinm(&center, &owner->lighting, effect->value[3], &active);
        break;
    }
    case 29: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createFireBurst(&position);
        break;
    }
    case 30: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createKaryu(&position);
        break;
    }
    case 31: {
        unsigned char *bytes = (unsigned char *)&effect->value[4];
        unsigned first = (bytes[0] << 16) | (bytes[1] << 8) | bytes[2];
        unsigned endColor = (bytes[3] << 16) | (bytes[4] << 8) | bytes[5];
        Vec4 location;
        unpackEffectPosition(&location, effect->value);
        createSpout(&location, effect->value[3], first, endColor);
        break;
    }
    case 32: {
        Actor *actor = effectActor(effect->option);
        createPuppet(&actor->lighting, &actor->health, effect->value[3]);
        break;
    }
    case 33: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createHandle(&position);
        break;
    }
    case 34: {
        Vec4 start, end;
        unpackEffectPosition(&start, effect->value);
        unpackEffectPosition(&end, &effect->value[3]);
        queueTrail(&start, &end);
        break;
    }

    case 40: {
        Actor *actor = effectActor(effect->option);
        createWrathOfHeaven(&actor->lighting, effect->value[3], 0);
        break;
    }
    case 41: {
        Actor *actor = effectActor(effect->option);
        createRfsDamage(&actor->lighting);
        break;
    }
    case 42: {
        Actor *actor = effectActor(effect->option);
        createRfsCharge(&actor->lighting);
        break;
    }
    case 43: {
        Actor *actor = effectActor(effect->option);
        createRfsPrayer(&actor->lighting, &actor->action);
        break;
    }
    case 44: {
        Actor *actor = effectActor(effect->option);
        createAfsPrayer(&actor->lighting, &actor->action);
        break;
    }
    case 60:
        START_TRACKED_EFFECT();
        createHadou(&recordedPositions[effect->option]);
        break;
    case 61:
        unpackEffectPosition(&recordedPositions[effect->option], effect->value);
        break;
    case 62:
        recordedTimers[effect->option] = 0;
        break;
    case 63: {
        Vec4 start, end;
        unpackEffectPosition(&start, effect->value);
        unpackEffectPosition(&end, &effect->value[3]);
        createMcGunEffect(&start, &end, 0);
        break;
    }

    case 80: {
        Actor *target = effectActor(effect->option);
        Vec4 location;
        unpackEffectPosition(&location, effect->value);
        createGunFire(&target->lighting, &location);
        break;
    }
    case 81: {
        Actor *actor = effectActor(effect->option);
        createNakSpark(&actor->lighting);
        break;
    }
    case 82: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createGunHit(&position);
        break;
    }
    case 83: {
        Vec4 direction;
        START_TRACKED_EFFECT();
        unpackEffectPosition(&direction, &effect->value[3]);
        createOfuda(&recordedPositions[effect->option], &direction, effect->value[6]);
        break;
    }
    case 84:
        recordedTimers[effect->option] = 0;
        break;
    case 85:
        unpackEffectPosition(&recordedPositions[effect->option], effect->value);
        break;
    case 86:
        recordedTimers[effect->option] = 0;
        break;
    case 87: {
        // Here the option selects the actor and the first word selects the timer.
        Actor *actor = effectActor(effect->option);
        recordedEffectId = (unsigned char)effect->value[0];
        recordedTimers[effect->value[0]] = 300;
        createKimTo(&actor->lighting);
        break;
    }
    case 88:
        recordedTimers[effect->value[0]] = 0;
        break;
    case 89: {
        Actor *actor = effectActor(effect->option);
        createKWarp(&actor->lighting);
        break;
    }
    case 90: {
        Actor *target = effectActor(effect->option);
        Vec4 location;
        unpackEffectPosition(&location, effect->value);
        createMagicGuard(&target->lighting, &location, effect->value[3]);
        break;
    }
    case 91: {
        Actor *actor = effectActor(effect->option);
        createPoison(&actor->lighting, effect->value[3]);
        break;
    }
    case 92:
    case 93:
        unpackEffectPosition(&recordedPositions[effect->option], effect->value);
        break;
    case 96: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        createRock(&position);
        break;
    }
    case 97: {
        Actor *actor = effectActor(effect->option);
        Actor *target = effectActor((unsigned char)effect->value[3]);
        createArmSpark(&actor->lighting, &target->lighting);
        // Fall through. This also starts the tracked enchant effect.
    }
    case 98:
        START_TRACKED_EFFECT();
        createEnchant(&recordedPositions[effect->option]);
        break;
    case 99:
        unpackEffectPosition(&recordedPositions[effect->option], effect->value);
        break;
    case 100: {
        Vec4 position;
        unpackEffectPosition(&position, effect->value);
        endEnchant(&position);
        break;
    }
    case 101:
        recordedTimers[effect->option] = 0;
        break;
    }
}
