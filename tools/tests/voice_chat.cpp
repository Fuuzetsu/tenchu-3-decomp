#include "fixture_voice_service.h"
#include "fixture_online_tasks.h"
#include "hosted_match.h"
#include "voice_chat.h"
#include "audio_api.h"
#include "mock_mixer_lists.h"
#include <cassert>
#include <cstring>

extern int voiceMessages[16], voiceMessageCount;
GameAudio *gameAudio;
VoiceService voiceService;
OnlineTasks onlineTasks;
int onlineTasksActive;
void *defaultVoiceMode;
unsigned char microphoneType, headphoneType;
static int status, connected, registrations, speaker, modes, masks, pumps;
static int muted, updates, microphone, headphones;
static unsigned presence;

AudioLock::AudioLock() {}
AudioLock::~AudioLock() {}
AudioPath::AudioPath() {}
AudioPath::~AudioPath() {}
TrackCache::TrackCache() {}
TrackCache::~TrackCache() {}
EffectSlot::EffectSlot() {}
ApiVector3::ApiVector3() {}
GameAudio::GameAudio() {}
AudioService::~AudioService() {}
AudioMixer::~AudioMixer() {}
void AudioMixer::service() {}
void *AudioMixer::device() { return this; }

int VoiceService::start(void *device, VoiceConfig *config, VoiceCallbacks *callbacks)
{
    assert(device == gameAudio->mixer && callbacks == &voiceCallbacks);
    assert(config->localTalkers == 1 && config->remoteTalkers == 1 && config->routes == 4);
    assert(!config->flags && config->effects == gameAudio && config->effectIndex == 8);
    return status;
}
int VoiceService::enable(int value) { assert(value == 1); return 0; }
int VoiceService::registerLocal(unsigned port) { assert(port == 2 && !registrations++); return 0; }
int VoiceService::unregisterLocal(unsigned port) { assert(port == 2 && registrations-- == 1); return 0; }
int VoiceService::routeToSpeakers(unsigned port, int enabled)
{
    assert(port == 2);
    speaker = enabled;
    return 0;
}
int VoiceService::headsetStatus(unsigned port, unsigned *state)
{
    assert(port == 2);
    state[0] = !connected;
    return 0;
}
int VoiceService::setMode(unsigned port, void *mode)
{
    assert(port == 2 && mode == defaultVoiceMode);
    ++modes;
    return 0;
}
int VoiceService::setMask(unsigned port, VoiceMask *mask)
{
    assert(port == 2 && mask == voiceMasks && mask->parameters[0] == -1);
    ++masks;
    return 0;
}
int OnlineTasks::isMuted(unsigned port, SessionUser user)
{
    assert(port == 2 && !std::memcmp(&user, &peerUser, sizeof(user)));
    return muted;
}
int OnlineTasks::ready() { return pumps == 3; }
int OnlineTasks::pump() { return ++pumps; }
int isSessionHost() { return sessionHost; }
int onlineSessionActive() { return 1; }
unsigned XGetDevices(void *type)
{
    assert(type == &microphoneType || type == &headphoneType);
    return type == &microphoneType ? microphone : headphones;
}
int XOnlineNotificationSetState(unsigned port, unsigned flags, NetworkSessionId id,
                               unsigned size, void *data)
{
    assert(port == 2 && !size && !data);
    assert(id.low == (sessionHost ? 25u : 62u) && id.high == 10);
    presence = flags;
    ++updates;
    return 1;
}

void testVoiceChat()
{
    GameAudio audio;
    AudioMixer mixer;
    audio.mixer = &mixer;
    mixer.effectsImage = &audio;
    gameAudio = &audio;
    onlinePort = 2;
    onlineTasksActive = 1;
    localAccount.user = {};
    assert(voiceState() == VoiceNoAccount);
    status = -1;
    assert(startVoiceChat() == StreamFailure && !voiceActive && !registrations);
    status = 0;
    localAccount.user = {33, 10, AccountVoiceBlocked};
    assert(voiceState() == VoiceRestricted);
    assert(!startVoiceChat() && voiceActive && voiceDisabled && !registrations);
    localAccount.user.flags = 0;
    assert(voiceState() == VoiceNoHeadset);
    assert(!startVoiceChat() && !voiceDisabled && voiceRegistered && registrations == 1);
    assert(speaker == 1 && speakerOutput == 1);
    hostedMatch.id = {25, 10};
    joinedSession = {62, 10};
    showPresence = signedIn = 1;
    voiceMode = VoiceOnSpeakers;
    voiceMessageCount = 0;
    sessionRecords.recordCount = 3;
    microphone = 4;
    headphones = 1;
    beginVoiceSession();
    assert(!sessionRecords.recordCount && pumps == 3 && modes == 1 && masks == 1);
    assert(!headsetReady && voiceMessages[0] == 1 && voiceMessages[1] == 4);
    assert(presence == 3 && updates == 1 && speaker && speakerOutput);

    VoiceCallbacks *callbacks = &voiceCallbacks;
    connected = 1;
    headphones = 4;
    assert(voiceState() == VoiceHasHeadset);
    assert(!callbacks->headsetChanged(2, 0));
    assert(headsetConnected && headsetReady && voiceMode == VoiceOnHeadset);
    assert(!speaker && !speakerOutput && voiceMessages[2] == 5 && presence == 11);
    sessionHost = hostingLobby = 1;
    assert(presenceFlags() == 27);
    muted = 1;
    updateVoiceChat();
    assert(!voiceRegistered && !registrations && voiceMessages[3] == 6 && presence == 27);
    muted = 0;
    updateVoiceChat();
    assert(voiceRegistered && registrations == 1 && voiceMessages[4] == 5);

    connected = 0;
    headphones = 0;
    assert(!callbacks->headsetChanged(2, 1));
    assert(!headsetConnected && !headsetReady && voiceMode == VoiceOnSpeakers && modes == 2);
    assert(speaker && speakerOutput && voiceMessages[5] == 4 && presence == 19);
    showPresence = 0;
    voiceDisabled = 1;
    updateVoiceChat();
    assert(!registrations && !voiceMode && !speaker && !presence);
    assert(voiceMessages[6] == 6 && voiceMessageCount == 7);
    assert(callbacks->unused2(0, 0, nullptr) == (int)0x80004001);
    assert(callbacks->unused3(0, 0, 0, nullptr) == (int)0x80004001);
    assert(callbacks->unused4(0, 0, nullptr) == (int)0x80004001);
    assert(callbacks->unused5(0) == (int)0x80004001);
    gameAudio = nullptr;
}
