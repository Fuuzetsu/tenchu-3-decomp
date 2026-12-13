#include "actor_animation.h"
#include "grapple.h"
#include "packet_api.h"

AnimationChange playerAnimationChanges[2];
PacketCursor *packetCursor;
static bool connected;
static int markers, packetStep;
static TexturedPacket marker;
int isSessionConnected() { return connected; }
PacketCursor *resetPacketBlend(PacketCursor *p) { assert(packetStep++ == 0); return p; }
PacketCursor *packetStatePair(PacketCursor *p, unsigned a, unsigned b)
{
    assert(packetStep++ == 1 && a == 1 && b == 1);
    return p;
}
PacketCursor *setPacketTexture(PacketCursor *p, int id)
{
    assert(packetStep++ == 2 && id == 2);
    return p;
}
PacketCursor *setPacketBlend(PacketCursor *p, unsigned mode)
{
    assert(packetStep++ == 3 && mode == 0x44);
    return p;
}
PacketCursor *submitTexturedQuad(PacketCursor *p, const TexturedPacket *quad)
{
    assert(packetStep++ == 4);
    marker = *quad;
    ++markers;
    return p;
}
PacketCursor *packetState(PacketCursor *p, unsigned value)
{
    assert(packetStep == 5 && !value);
    packetStep = 0;
    return p;
}

static void checkAimMarker()
{
    drawAimMarker(1, 1, 2);
    drawAimMarker(0, 1, 0);
    assert(!markers);
    for (int session : {0, 1, 2, 3}) {
        gameFlags = session == 0 ? 0 : SplitScreen;
        online = connected = session >= 2;
        host = session == 2;
        for (int player : {0, 1}) {
            for (int valid : {0, 1}) {
                markers = 0;
                auto &bits = playerAnimationChanges[player].actorIndex;
                bits = 7;
                drawAimMarker(1, valid, player);
                assert(bits == (host ? (valid ? 0x67 : 0x47) : 7));
                assert(markers == (!connected || player == !host));
                if (!markers)
                    continue;
                int x = session == 1 ? (player ? 480 : 160) : 320;
                assert(marker.flags == 0x156 && marker.position[0].z == 0xffffef);
                assert(marker.position[0].x == (x-16)*16 + 0x6c00);
                assert(marker.position[3].x == (x+16)*16 + 0x6c00);
                assert(marker.position[0].y == 0x7f80 && marker.position[3].y == 0x8080);
                assert(marker.color[0].rgba == (valid ? 0xc6d0d0d0u : 0xc6505050u));
                assert(marker.uv[0].u == 0xe08 && marker.uv[3].v == 0x408);
            }
        }
    }
    connected = false;
    host = online = gameFlags = 0;
}

static void checkGrappleTarget()
{
    WorldItem item = {};
    GrappleTarget target = {};
    actor = {};
    actor.cameraSlot = &primaryCamera;
    item.owner = &actor;
    target.range = 100;
    Vec4 hand = {11, 12, 13, 1};
    primaryCamera->target = hand;
    primaryCamera->eye = {11, 12, 12, 1};
    floorHeight = 0;
    assert(aimGrapple(&item, &target) && target.surface == 0x40000);
    assert(target.position.z == 23 && grappleTrace.z == 10);
    assert(item.radius == 1 && item.height == 1 && item.position.z == 13);
    primaryCamera->eye = {8, 12, 9, 1};
    assert(aimGrapple(&item, &target));
    assert(nearValue(target.position.x, hand.x) && nearValue(target.position.z, hand.z));
    grappleContact = {};
    grappleContact.count = 1;
    grappleContact.point = {11, -88, 13, 1};
    grappleContact.face.flags = 8;
    assert(!checkGrapplePath(&item, &target, &hand) && target.surface == 8);
    assert(target.position.y == -88);
    floorHeight = 1000;
    grappleContact.face.flags = 4;
    assert(checkGrapplePath(&item, &target, &hand) && target.surface == 4);
    grappleContact.point.y -= 0.25f;
    assert(!checkGrapplePath(&item, &target, &hand));
    grappleContact.count = 0;
    grappleContact.normalCount = 1;
    grappleContact.normalDistance = -30;
    grappleContact.normalPoint = {11, -25, 14, 1};
    grappleContact.normalFace.flags = 0x100;
    assert(!checkGrapplePath(&item, &target, &hand));
    grappleContact.normalDistance = 29.5f;
    assert(checkGrapplePath(&item, &target, &hand));
    assert(target.surface == 0x100 && target.position.y == -25);
    item.owner = nullptr;
    assert(!grappleInRange(&item, &hand, 100));
    grappleContact = {};
}

static void checkGrappleMotion()
{
    Vec4 hand = {11, 12, 13, 1}, target = {11, -138, 13, 1};
    actor = {};
    actor.action = 61;
    actor.stateFlags = 16;
    WorldItem hook = {};
    hook.category = ItemCodeBase;
    hook.owner = &actor;
    hook.ownerAction = actor.action;
    gameFlags = SplitScreen;
    fireGrapple(&hook, &hand, &target, 30, 0, 0);
    assert(lastSound == 53 && hook.action == moveGrapple && hook.alternate == redrawGrapple);
    assert(hook.spawnMode == 2 && hook.grapple.duration == 5 && !grappleStatus(&hook));
    clearRecordedEffects();
    online = host = 1;
    int lights = impactLights;
    for (int i = 1; i <= 4; ++i) {
        resetEffectQueue();
        hook.action(&hook);
        assert(hook.position.y == 12-30*i && hook.grapple.points == i);
        if (i == 1) {
            assert(!effectCount[0] && !longEffectCount);
            assert(nearValue(hook.lighting.position.y, hook.position.y-0.3f));
            continue;
        }
        assert(longEffectCount == i-1 && longEffects[i-2].type == 34);
        for (int view = 0; view < 2; ++view) {
            checkHookStrip(i, hand, view);
            auto *last = EFFECT_WORDS(view) + 22 + (i-1)*6;
            assert(last[1].scalar == -hook.lighting.position.y);
        }
    }
    hook.action(&hook);
    assert(hook.action == settleGrapple && impactLights == lights+1 && hook.grapple.points == 4);
    for (int i = 0; i < 8; ++i) {
        resetEffectQueue();
        hook.action(&hook);
        assert(bool(grappleAttached(&hook)) == (i == 7));
    }
    assert(hook.action == holdGrapple && grappleStatus(&hook) == GrappleAttached);
    assert(hook.grapple.draw == drawTightGrapple);
    hook.lighting.position = target;
    resetEffectQueue();
    hook.alternate(&hook);
    checkHookStrip(7, hand, 0);
    checkHookStrip(7, hand, 1);
    assert(longEffects[longEffectCount-1].value[4] == -168);
    resetEffectQueue();
    hook.displacement = {0, -30, 0, 0};
    drawLooseGrapple(&hook, &hook);
    // The count in this path advances only once after the loop.
    assert(effectWordCount[0] == 23 + 6*6);
    assert(EFFECT_WORDS(0)[effectWordCount[0]-1].bits == 1);
    actor.stateFlags = 0;
    hook.action(&hook);
    assert(grappleStatus(&hook) == GrappleFailed);
    hook.flags = 0;
    target.y = 20;
    fireGrapple(&hook, &hand, &target, 30, 0, 0);
    hook.action(&hook);
    assert(grappleMissed(&hook) && (hook.flags & RetireItem));
    hook.flags = 0;
    fireGrapple(&hook, &hand, &target, 30, 0, 1);
    assert(hook.action == waitForGrappleEnd && grappleAttached(&hook));
    actor.lighting.rotation.x = 1;
    ++actor.action;
    hook.action(&hook);
    assert((hook.flags & RetireItem) && !actor.lighting.rotation.x);
    gameFlags = host = online = 0;
}
