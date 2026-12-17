#include "skill_actions.h"
#include "effect_playback.h"

static int calls, effects;
static LongEffect rage;

int playItemAlert(CollisionBody *source, short index)
{
    assert(source == &peer && index == 1);
    ++calls;
    return 1;
}

Task *spawnChangeEffect(const Vec4 *, int) { assert(false); return nullptr; }
int setActorAppearance(ModelLighting *, int) { assert(false); return 0; }

void recordEffect(const LongEffect *effect, int extended)
{
    assert(extended && online && sessionHost);
    rage = *effect;
    ++effects;
}

static void skillActions()
{
    for (int frame : {32, 33}) {
        reset();
        calls = 0;
        peer.action = 55;
        peer.buttons = LeftTrigger;
        tesshuAnimalCall(&peer);
        assert(peer.phase == 1 && peer.animation == 128);
        peer.lighting.frame = 32;
        tesshuAnimalCall(&peer);
        assert(!calls && peer.phase == 1);
        peer.lighting.frame = frame;
        peer.buttons = 0;
        tesshuAnimalCall(&peer);
        if (frame == 32) {
            assert(!calls && peer.action == 3 && peer.animation == 12);
        } else {
            assert(calls == 1 && peer.phase == 2);
            peer.flags |= AnimationEnded;
            tesshuAnimalCall(&peer);
            assert(calls == 1 && peer.action == 16 && peer.animation == 135);
        }
    }
    for (int mode : {0, 1, 2}) {
        for (int hz : {50, 60}) {
            reset();
            gameFlags = hz == 50 ? Timing50Hz : 0;
            online = mode != 0;
            sessionHost = mode == 2;
            effects = 0;
            peer.action = 56;
            enrageAction(&peer);
            assert(peer.animation == 172 && peer.phase == 1 && (peer.flags & AnchorsSet));
            peer.lighting.frame = 118;
            enrageAction(&peer);
            assert(!peer.enrageTime && !effects && lastEvent == FrameSound);
            peer.lighting.frame = 119;
            enrageAction(&peer);
            assert(peer.enrageTime == 10 * hz && peer.phase == 2);
            updateActorTimers(&peer);
            peer.flags |= AnimationEnded;
            if (!mode)
                peer.stateFlags |= 0x200;
            enrageAction(&peer);
            assert(peer.action == (mode ? 3 : 28) && peer.enrageTime == 10 * hz - 1);
            assert(effects == sessionHost);
            if (sessionHost) {
                LongEffect expected = {};
                expected.type = 7;
                expected.option = 1;
                expected.value[3] = 10 * hz;
                assert(!std::memcmp(&expected, &rage, sizeof(rage)));
            }
            missionStats[1].stealthGauge = 0;
            inputCodes = 0;
            beginAttack(&peer, 20, 0, 0x20000, 10);
            assert(peer.damage == 25 && (peer.damageFlags & 0x400000));
            for (int i = 0; i < 10 * hz; ++i)
                updateActorTimers(&peer);
            beginAttack(&peer, 20, 0, 0x20000, 10);
            assert(!peer.enrageTime && peer.damage == 20 && !(peer.damageFlags & 0x400000));
        }
    }
    sessionHost = 0;
    for (auto action : {rikimaruMindControl, ayameMindControl}) {
        reset();
        player.action = 56;
        action(&player);
        assert(player.phase == 1 && player.animation == 129 && player.landingBlend == 53);
        auto hit = player.events[4];
        assert(hit.frame == 46 && hit.type == FrameBeginAttack && (hit.value & 0x4000));
        assert(hit.param == (action == rikimaruMindControl ? 0xa0000u : 0x20000u));
        player.flags |= AnimationEnded;
        action(&player);
        assert(lastEvent == FrameEffect && player.action == 3);
    }
}
