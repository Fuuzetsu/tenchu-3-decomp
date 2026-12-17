#include "voice_api.h"
#include <cassert>

static int handle, device, modes, releaseCount, remotes, localStatus, remoteStatus;
static int createStatus, speaking = 1, connected = 1, reads, pumps;
static unsigned priorities[2][5], localMask;
void *defaultVoiceMode = &handle, *secondaryVoiceMode = &device;

extern "C" int createVoiceEngine(VoiceConfig *config, void **engine)
{
    assert(!*engine && config->remoteTalkers == 2);
    if (createStatus >= 0)
        *engine = &handle;
    return createStatus;
}

extern "C" int releaseVoiceEngine(void *engine)
{
    assert(engine == &handle && !localMask && !remotes);
    return ++releaseCount;
}

extern "C" int addVoiceMode(void *engine, void *mode)
{
    assert(engine == &handle && mode == (modes ? defaultVoiceMode : secondaryVoiceMode));
    return ++modes;
}

extern "C" int setVoiceCallbacks(void *engine, VoiceCallbacks *callbacks)
{
    assert(engine == &handle && modes == 2 && !callbacks);
    return 0;
}

extern "C" int registerLocalVoice(void *engine, unsigned port)
{
    assert(engine == &handle && !(localMask & (1 << port)));
    if (localStatus >= 0)
        localMask |= 1 << port;
    return localStatus;
}

extern "C" int unregisterLocalVoice(void *engine, unsigned port)
{
    assert(engine == &handle && (localMask & (1 << port)));
    localMask &= ~(1 << port);
    return localStatus;
}

extern "C" int registerRemoteVoice(void *engine, SessionUser user)
{
    assert(engine == &handle && user.low == 91);
    if (remoteStatus >= 0)
        ++remotes;
    return remoteStatus;
}

extern "C" int unregisterRemoteVoice(void *engine, SessionUser user)
{
    assert(engine == &handle && user.low == 91 && remotes > 0);
    --remotes;
    return 0;
}

extern "C" int setVoiceRouting(void *engine, SessionUser user, unsigned port, VoiceRouting *routing)
{
    assert(engine == &handle && user.low == 91 && port == 4);
    assert(routing->count == 1 && routing->channels->bin == 26 && !routing->channels->volume);
    return 0;
}

extern "C" int setVoicePriority(void *engine, SessionUser user, unsigned port, unsigned priority)
{
    assert(engine == &handle && port < 5 && user.low == 91);
    assert(port == 4 || (localMask & (1 << port)));
    priorities[user.flags & 1][port] = priority;
    return 0;
}

extern "C" int getHeadsetStatus(void *engine, unsigned port, unsigned *state)
{
    assert(engine == &handle && port < 4);
    state[0] = !connected;
    state[1] = 0;
    return 0;
}

extern "C" int remoteVoiceActive(void *engine, SessionUser user)
{
    assert(engine == &handle);
    ++reads;
    return speaking;
}

extern "C" int processVoice(void *engine)
{
    assert(engine == &handle);
    return ++pumps;
}

int main()
{
    static_assert(sizeof(RemoteTalker) == 60);
    const unsigned silent = ~0u;
    VoiceService &voice = voiceService;
    VoiceConfig config = {};
    config.remoteTalkers = 2;
    config.localTalkers = 1;
    SessionUser user = {};
    user.low = 91;
    user.high = 4;
    SessionUser guest = user;
    guest.flags = 1;
    createStatus = -1;
    assert(voice.start(&device, &config, nullptr) < 0 && !modes && !voice.engine);
    createStatus = 0;
    assert(!voice.start(&device, &config, nullptr) && voice.capacity == 2);
    assert(voice.device == &device && voice.pump() == 1);
    assert(!voice.isAudible(user, 0) && !reads);
    assert(voice.setPriority(user, 0, 1) < 0 && voice.setMuted(user, 0, 1) < 0);
    localStatus = -2;
    assert(voice.registerLocal(0) == -2 && !voice.registered[0]);
    localStatus = 0;
    assert(!voice.registerLocal(0) && !voice.registerLocal(2));
    remoteStatus = -3;
    assert(voice.registerRemote(user) == -3 && !voice.used);
    remoteStatus = 0;
    assert(!voice.registerRemote(user));
    user.flags = 4;
    assert(!voice.registerRemote(user) && voice.used == 1 && remotes == 1);
    assert(!voice.registerRemote(guest) && voice.used == 2 && remotes == 2);
    assert(!voice.isAudible(user, 0));
    assert(!voice.setPriority(user, 0, 7) && voice.isAudible(user, 0));
    assert(!voice.setPriority(user, 2, 3));
    assert(priorities[0][0] == 7 && priorities[0][2] == 3 && priorities[0][4] == silent);
    connected = 0;
    assert(!voice.isAudible(user, 2));
    assert(!voice.routeToSpeakers(2, 1) && voice.isAudible(user, 2));
    assert(!voice.routeToSpeakers(0, 1));
    assert(priorities[0][0] == silent && priorities[0][2] == silent && priorities[0][4] == 3);
    assert(!voice.setMuted(user, 2, 1) && !voice.isAudible(user, 2));
    assert(priorities[0][4] == 7 && priorities[1][4] == silent);
    voice.talkers[0].blocked[0] = 1;
    assert(!voice.updateRouting(voice.talkers) && priorities[0][4] == silent);
    assert(!voice.isAudible(user, 0));
    assert(!voice.setMuted(user, 2, 0) && priorities[0][4] == 3);
    speaking = 0;
    assert(!voice.isAudible(user, 2));
    assert(!voice.unregisterRemotes() && !remotes && !voice.used);
    localStatus = -4;
    assert(voice.unregisterLocal(2) == -4 && !voice.registered[2]);
    assert(!voice.stop() && !voice.engine && !voice.talkers && !voice.capacity);
    assert(!voice.stop() && releaseCount == 1);
}
