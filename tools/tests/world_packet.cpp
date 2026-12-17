#include "block_pool.h"
#include "health_display.h"
#include "hud_frames.h"
#include "recorded_frame.h"
#include "scene_actor.h"
#include "sound_frame.h"
#include "world_packet.h"
#include <cassert>
#include <cstddef>
#include <cstring>

static_assert(sizeof(WorldUpdate) == 1248 && offsetof(WorldUpdate, records) == 216);
static_assert(sizeof(WorldDisplay) == 22 && offsetof(WorldDisplay, objective) == 18);
static_assert(sizeof(PoseBatch) == 20 && sizeof(AnimationBatch) == 20);
static_assert(sizeof(HealthBatch) == 8 && sizeof(AttachmentBatch) == 8);
static_assert(sizeof(WorldGauge) == 2 && sizeof(WorldSound) == 8);

unsigned worldSequence, guestAddress = 1, hostAddress = 2;
int sessionHost, jointPlayback, jointLeader, viewPlaybackFrame, eventReadFrame;
ActorFrame playerFrames[2][PlaybackFrames], enemyFrames[PlaybackActors][PlaybackFrames];
PlayerAlertFrame alertFrames[PlaybackFrames];
LoadoutFrame loadoutFrames[PlaybackFrames];
RecordedFrame effectFrames[PlaybackFrames];
RecordedView recordedViews[PlaybackFrames];
SoundFrame soundFrames[PlaybackFrames];
HealthFrame healthFrames[PlaybackFrames];
ObjectiveFrame objectiveFrames[PlaybackFrames];
SessionMarkers sessionMarkers;
StageActors stageActors;
Actor *playerActors[2];

static Actor victim, guest, *target, *scenePlayer;
static WorldUpdate packet;
static int sent, payload;
alignas(16) static unsigned char memory[8192];
static unsigned char bits[8];
static Allocation allocations[4];

Actor *jointTarget() { return target; }
Actor *jointPlayer(int index) { assert(index == 1); return scenePlayer; }

SessionAddress::SessionAddress(const unsigned &ip, unsigned short portNumber)
{
    address = ip;
    port = portNumber;
}
SessionAddress *SessionAddress::get() { return this; }

int sendSessionPacket(SessionPacket *message, SessionAddress *to)
{
    assert(to->address == (sessionHost ? guestAddress : hostAddress) && to->port == 1000);
    assert(message->kind() == WorldFrames);
    payload = message->size() - 4;
    assert(payload == 216 + worldRecordBytes && payload <= 1248);
    packet = {};
    std::memcpy(&packet, message->data(), payload);
    ++sent;
    return -1;
}

static void send()
{
    unsigned last = worldSequence;
    int before = sent;
    assert(sendWorldFrames() && sent == before + 1);
    assert(worldSequence == last + 4);
    for (auto &allocation : allocations)
        assert(!allocation.handle);
}

static void masks()
{
    using Detect = int (*)(int);
    Detect detect[] = {attachmentChanged, healthChanged, poseChanged, animationChanged};
    for (int index = 0; index < 14; ++index) {
        ActorFrame *frames = index < 2 ? playerFrames[index] : enemyFrames[index - 2];
        for (unsigned sequence = 0; sequence <= 120; sequence += 4) {
            worldSequence = sequence;
            assert(attachmentChanged(index) == !(sequence % 60));
            assert(healthChanged(index) == !(sequence % 60));
            assert(poseChanged(index) == !sequence && animationChanged(index) == !sequence);
        }
        worldSequence = 4;
        for (viewPlaybackFrame = 0; viewPlaybackFrame < 200; viewPlaybackFrame += 4) {
            for (int step = -1; step < 4; ++step) {
                ActorFrame &pose = frames[(viewPlaybackFrame + step + 200) % 200];
                for (int byte = 0; byte < 22; ++byte) {
                    auto &field = reinterpret_cast<unsigned char *>(&pose)[byte];
                    field = 1;
                    int group = byte < 10 ? 2 : byte < 14 ? 1 : byte < 16 ? 0 : 3;
                    for (int g = 0; g < 4; ++g)
                        assert(detect[g](index) == (group == g));
                    field = 0;
                }
            }
        }
        viewPlaybackFrame = 0;
        jointPlayback = 1;
        for (int other = -1; other < 12; ++other) {
            target = other == -1 ? nullptr : &victim;
            victim.actorIndex = other;
            for (Detect fn : detect)
                assert(fn(index) == (index < 2 || index == other + 2));
        }
        jointPlayback = 0;
    }
}

template <class T> static T read(int pos)
{
    assert(pos >= 0 && pos + sizeof(T) <= payload - 216);
    T entry;
    std::memcpy(&entry, packet.records + pos, sizeof(T));
    return entry;
}

static void fullPacket()
{
    stageActors.count = 12;
    sessionHost = jointLeader = jointPlayback = 1;
    worldSequence = 0;
    viewPlaybackFrame = 196;
    for (int f = 0; f < 4; ++f) {
        int t = 196 + f;
        for (int i = 0; i < 14; ++i) {
            ActorFrame &a = i < 2 ? playerFrames[i][t] : enemyFrames[i - 2][t];
            a.x = -110 * i + f;
            a.y = 2 * i + f;
            a.z = -100 * i + f;
            a.pitch = i - f;
            a.heading = 1000 * i + f;
            a.health = 256 + 10 * i + f;
            a.previousHealth = 10 * i + 5;
            a.attachment = 3000 + 10 * i + f;
            a.change.actorIndex = i + 64;
            a.change.source = f;
            a.change.alternate = 1;
            a.change.animation = 20 + i;
            a.change.blendFrames = -1 - f;
            a.change.unknownByte = 201;
        }
        recordedViews[t].focalLength = 430 + f;
        recordedViews[t].startTarget[0] = 12 + f;
        recordedViews[t].endEye[1] = -38 + f;
        alertFrames[t].distance = 1998.5f + f;
        alertFrames[t].alert = 16 + f;
        objectiveFrames[t].total = 9;
        objectiveFrames[t].value = 0x12345678;
        LoadoutFrame &bag = loadoutFrames[t];
        bag.size = 7;
        bag.cursor = 0x12;
        bag.extra = -4;
        bag.selected = f % 2 ? -1 : f;
        bag.previous = f < 2 ? 5 : -1;
        for (int j = 0; j < 7; ++j) {
            bag.items[j] = j + 1;
            bag.counts[j] = 20 - j;
        }
        healthFrames[t].count = f == 3 ? 2 : f;
        for (int j = 0; j < healthFrames[t].count; ++j) {
            healthFrames[t].actors[j] = 10 * f + j;
            healthFrames[t].flags[j] = 128 + j;
        }
    }
    sessionMarkers.count = 6;
    for (int j = 0; j < 6; ++j)
        sessionMarkers.points[j] = {short(50 * j), short(100 - j)};
    assert(packPlayerFrames() && worldRecordBytes == 112);
    assert(packEnemyFrames() && worldRecordBytes == 820 && !sessionMarkers.count);
    send();
    assert(!packet.sequence && payload == 1036);
    assert(packet.attachments == 0x3fff && packet.health == 0x3fff);
    assert(packet.poses == 0x3fff && packet.animations == 0x3fff);
    assert(packet.first.focalLength == 430 && packet.last.focalLength == 433);
    assert(packet.first.startTarget[0] == 12 && packet.last.endEye[1] == -35);
    for (int i = 0; i < 14; ++i) {
        int base = i < 2 ? 0 : 112;
        int actors = i < 2 ? 2 : 12;
        int index = i < 2 ? i : i - 2;
        auto gear = read<AttachmentBatch>(base + index * 8);
        auto hp = read<HealthBatch>(base + actors * 8 + index * 8);
        auto pose = read<PoseBatch>(base + actors * 16 + index * 20);
        auto animation = read<AnimationBatch>(base + actors * 36 + index * 20);
        assert(pose.first.x == -110 * i && pose.last.z == -100 * i + 3);
        assert(pose.first.pitch == i && pose.last.heading == 1000 * i + 3);
        for (int f = 0; f < 4; ++f) {
            assert(gear.model[f] == 3000 + 10 * i + f);
            assert(hp.value[f].current == 10 * i + f && hp.value[f].previous == 10 * i + 5);
            assert(animation.source[f] == (i < 2 ? 128 + f : f));
            assert(animation.change[f].actorIndex == 64 + i && animation.change[f].animation == 20 + i);
            assert(animation.change[f].blendFrames == -1 - f && animation.change[f].unknown == 201);
        }
    }
    for (int f = 0; f < 4; ++f) {
        WorldDisplay &display = packet.display[f];
        assert(display.size == 7 && display.cursor == 0x12 && display.extra == -4);
        assert(display.items[0] == 2 && display.items[5] == 7 && display.counts[0] == 19);
        assert((unsigned char)display.selection == (f % 2 ? 15 : f) + (f < 2 ? 80 : 240));
        assert(display.alert == (f << 12) + (f < 2 ? 1998 + f : 2000));
        assert(display.objective == 0xf1345678u);
    }
    for (int i = 0; i < 6; ++i) {
        SessionPoint p = read<SessionPoint>(784 + i * 4);
        assert(p.x == 50 * i && p.y == 100 - i);
    }
    assert(!packet.gauges.first && packet.gauges.second == 1 &&
           packet.gauges.third == 2 && packet.gauges.fourth == 2);
    assert(read<WorldGauge>(808).actor == 10 && read<WorldGauge>(816).actor == 31);
    assert(read<WorldGauge>(816).flags == 129 && read<WorldGauge>(818).actor == 255);
    jointPlayback = jointLeader = 0;
    viewPlaybackFrame = 4;
    assert(packPlayerFrames() && packEnemyFrames() && !worldRecordBytes);
    send();
    assert(payload == 216 && packet.sequence == 4 && !packet.attachments && !packet.poses);
}

static void mixedEvents()
{
    eventReadFrame = 196;
    sessionHost = 0;
    playerActors[1] = &guest;
    guest.stagePosition.x = 100;
    RecordedFrame &frame = effectFrames[196];
    frame.rotatedStart = 1;
    frame.rotatedCount = 2;
    frame.longStart = 3;
    frame.longCount = 1;
    frame.itemStart = 8;
    frame.itemCount = 2;
    frame.shortStart = 10;
    frame.shortCount = 1;
    frame.rotated[1] = {21, {10, -100, 0}, {123}};
    frame.rotated[2] = {22, {10, 0, 0}, {321}};
    frame.full[3] = {17, 1, {0, 0, 2}};
    frame.items[8] = {71, {0, 0, 0}};
    frame.items[9] = {72, {99, 0, 0}};
    frame.brief[10] = {19, 2, {0, 0, 4}};
    effectFrames[198].itemCount = 1;
    effectFrames[198].items[0].model = 42;
    SoundFrame &sounds = soundFrames[199];
    sounds.count = 3;
    sounds.id[0] = 100;
    sounds.id[1] = 101;
    sounds.id[2] = 102;
    sounds.x[0] = 0;
    sounds.x[1] = 90;
    sounds.x[2] = 110;
    assert(packPlayerFrames() && packEnemyFrames());
    send();
    assert(worldRecordBytes == 104 && packet.rotated.first == 2 && packet.full.first == 1);
    assert(packet.items.first == 2 && packet.items.third == 1 && packet.brief.first == 1);
    assert(packet.sounds.fourth == 3 && !packet.sounds.first);
    assert(read<RotatedItem>(0).model == 22 && read<RotatedItem>(16).model == 21);
    assert(read<LongEffect>(32).type == 17);
    assert(read<PackedItem>(48).model == 72 && read<PackedItem>(56).model == 71);
    assert(read<ShortEffect>(64).type == 19 && read<PackedItem>(72).model == 42);
    assert(read<WorldSound>(80).id == 101 && read<WorldSound>(88).id == 102);
    assert(read<WorldSound>(96).id == 100);
    jointPlayback = 1;
    scenePlayer = &guest;
    guest.lighting.position.x = -50;
    worldRecordBytes = 0;
    send();
    assert(read<PackedItem>(48).model == 71 && read<WorldSound>(80).id == 100);
    jointPlayback = 0;
    playerActors[1] = nullptr;
    frame = {};
    effectFrames[198] = {};
    sounds = {};
}

static void budget()
{
    eventReadFrame = 0;
    auto &first = effectFrames[0];
    auto &second = effectFrames[1];
    first.rotatedCount = 1;
    first.rotated[0].model = 90;
    second.itemCount = 1;
    second.items[0] = {22, {100, 0, 0}};
    // An exact fit fails the strict test. The smaller, more distant
    // object fits, but the sender then copies the first object instead.
    worldRecordBytes = 1016;
    send();
    assert(packet.rotated.first == 1 && !packet.items.second && payload == 1248);
    assert(read<RotatedItem>(1016).model == 90);
    worldRecordBytes = 1008;
    send();
    assert(worldRecordBytes == 1024 && packet.rotated.first == 1 && !packet.items.second);
    worldRecordBytes = 1004;
    send();
    assert(worldRecordBytes == 1028 && packet.rotated.first == 1 && packet.items.second == 1);

    // The sixteenth item is counted out. A farther sound adds a slot,
    // causing the prefix to include that item and drop the sound.
    first = {};
    second = {};
    first.itemCount = second.itemCount = 8;
    soundFrames[1].count = 1;
    soundFrames[1].x[0] = 100;
    worldRecordBytes = 0;
    send();
    assert(packet.items.first == 8 && packet.items.second == 8 && !packet.sounds.second);
    assert(worldRecordBytes == 128);
    soundFrames[1].count = 0;
    worldRecordBytes = 0;
    send();
    assert(packet.items.first == 8 && packet.items.second == 7 && worldRecordBytes == 120);
}

int main()
{
    assert(resourcePool.init(memory, sizeof(memory), bits, 128, allocations, 4));
    masks();
    fullPacket();
    mixedEvents();
    budget();
}
