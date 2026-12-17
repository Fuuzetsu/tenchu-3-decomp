#include "voice_api.h"

VoiceService voiceService;

VoiceService::VoiceService()
{
    engine = 0;
    device = 0;
    capacity = 0;
    used = 0;
    talkers = 0;
    for (unsigned port = 0; port < 4; ++port) {
        registered[port] = 0;
        speakers[port] = 0;
    }
}

VoiceService::~VoiceService()
{
    stop();
}

int VoiceService::start(void *soundDevice, VoiceConfig *config, VoiceCallbacks *callbacks)
{
    device = soundDevice;
    int result = createVoiceEngine(config, &engine);
    if (result < 0)
        return result;
    addVoiceMode(engine, secondaryVoiceMode);
    addVoiceMode(engine, defaultVoiceMode);
    setVoiceCallbacks(engine, callbacks);
    capacity = config->remoteTalkers;
    talkers = new RemoteTalker[capacity];
    if (!talkers) {
        stop();
        return 0x8007000e;
    }
    return 0;
}

int VoiceService::stop()
{
    device = 0;
    if (talkers) {
        delete[] talkers;
        talkers = 0;
    }
    for (unsigned port = 0; port < 4; ++port) {
        if (registered[port])
            unregisterLocal(port);
    }
    if (engine) {
        releaseVoiceEngine(engine);
        engine = 0;
    }
    capacity = 0;
    used = 0;
    return 0;
}

int VoiceService::registerRemote(SessionUser user)
{
    if (findRemote(user, 0) >= 0)
        return 0;
    int result = registerRemoteVoice(engine, user);
    if (result < 0)
        return result;

    VoiceChannel channel;
    channel.bin = 26;
    channel.volume = 0;
    VoiceRouting routes;
    routes.count = 1;
    routes.channels = &channel;
    setVoiceRouting(engine, user, SpeakerPort, &routes);

    RemoteTalker *participant = &talkers[used];
    participant->user = user;
    for (unsigned port = 0; port < 4; ++port) {
        participant->muted[port] = 0;
        participant->blocked[port] = 0;
        participant->priority[port] = Silent;
    }
    ++used;
    return 0;
}

int VoiceService::unregisterRemotes()
{
    for (unsigned i = 0; i < used; ++i)
        unregisterRemoteVoice(engine, talkers[i].user);
    used = 0;
    return 0;
}

int VoiceService::setPriority(SessionUser user, unsigned port, int priority)
{
    unsigned index;
    if (findRemote(user, &index) < 0)
        return 0x80004005;
    RemoteTalker *talker = &talkers[index];
    talker->priority[port] = priority;
    if (updateRouting(talker) < 0)
        return 0x80004005;
    return 0;
}

int VoiceService::registerLocal(unsigned port)
{
    int result = 0;
    result = registerLocalVoice(engine, port);
    if (result < 0)
        return result;
    registered[port] = 1;
    return result;
}

int VoiceService::unregisterLocal(unsigned port)
{
    int result = 0;
    registered[port] = 0;
    result = unregisterLocalVoice(engine, port);
    if (result < 0)
        return result;
    return result;
}

int VoiceService::updateRouting(RemoteTalker *talker)
{
    // The shared speaker output uses the lowest eligible numeric priority.
    unsigned speakerPriority = Silent;
    for (unsigned port = 0; port < 4; ++port) {
        if (!registered[port])
            continue;
        if (!speakers[port]) {
            unsigned priority = talker->priority[port];
            if (talker->muted[port] || talker->blocked[port])
                priority = Silent;
            setVoicePriority(engine, talker->user, port, priority);
        } else {
            setVoicePriority(engine, talker->user, port, Silent);
            if (!talker->muted[port] && !talker->blocked[port] &&
                talker->priority[port] < speakerPriority)
                speakerPriority = talker->priority[port];
        }
    }
    setVoicePriority(engine, talker->user, SpeakerPort, speakerPriority);
    return 0;
}

int VoiceService::routeToSpeakers(unsigned port, int enabled)
{
    speakers[port] = enabled;
    for (unsigned i = 0; i < used; ++i)
        updateRouting(&talkers[i]);
    return 0;
}

int VoiceService::setMuted(SessionUser user, unsigned port, int muted)
{
    unsigned index;
    if (findRemote(user, &index) < 0)
        return 0x80004005;
    RemoteTalker *talker = &talkers[index];
    talker->muted[port] = muted;
    updateRouting(talker);
    return 0;
}

int VoiceService::isAudible(SessionUser user, unsigned port)
{
    if (!registered[port])
        return 0;
    int audible = remoteVoiceActive(engine, user);
    unsigned deviceState[2];
    getHeadsetStatus(engine, port, deviceState);
    int connected = deviceState[0] == 0;
    if (audible) {
        unsigned index;
        if (findRemote(user, &index) < 0)
            return 0;
        RemoteTalker *talker = &talkers[index];
        if (talker->muted[port] || talker->blocked[port] || talker->priority[port] == Silent)
            audible = 0;
        if (!connected && !speakers[port])
            audible = 0;
    }
    return audible;
}

int VoiceService::findRemote(SessionUser user, unsigned *index)
{
    for (unsigned i = 0; i < used; ++i) {
        if (talkers[i].user.id == user.id && (talkers[i].user.flags & 3) == (user.flags & 3)) {
            if (index)
                *index = i;
            return 0;
        }
    }
    return 0x80004005;
}

int VoiceService::setMask(unsigned port, VoiceMask *mask)
{
    return setVoiceMask(engine, port, mask);
}

int VoiceService::headsetStatus(unsigned port, unsigned *state)
{
    return getHeadsetStatus(engine, port, state);
}

int VoiceService::enable(int value)
{
    return enableVoice(engine, value);
}

int VoiceService::receive(SessionUser user, unsigned char *data, int size)
{
    return receiveVoice(engine, user, data, size);
}

int VoiceService::setMode(unsigned port, void *mode)
{
    return setVoiceMode(engine, port, mode);
}

int VoiceService::pump()
{
    return processVoice(engine);
}
