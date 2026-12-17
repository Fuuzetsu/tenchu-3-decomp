#include "audio_api.h"
#include "linkage.h"
#include "voice_chat.h"

DATA_SECTION void *voiceDevice = 0;
DATA_SECTION int voiceActive = 0;
DATA_SECTION int voiceRegistered = 0;
DATA_SECTION int speakerOutput = 0;
DATA_SECTION unsigned onlinePort = 0;

void *AudioMixer::effectImage()
{
    return effectsImage;
}

void *GameAudio::soundDevice()
{
    return mixer->device();
}

AudioMixer *GameAudio::getMixer()
{
    return mixer;
}

int voiceState()
{
    unsigned state[2];
    if (!(localAccount.user.low | localAccount.user.high))
        return VoiceNoAccount;
    if (localAccount.user.flags & AccountVoiceBlocked)
        return VoiceRestricted;
    voiceService.headsetStatus(onlinePort, state);
    if (!state[0])
        return VoiceHasHeadset;
    return VoiceNoHeadset;
}

int startVoiceChat()
{
    voiceDevice = gameAudio->soundDevice();
    VoiceConfig config = {0};
    config.localTalkers = 1;
    config.remoteTalkers = 1;
    config.routes = 4;
    config.flags = 0;
    config.effects = gameAudio->getMixer()->effectImage();
    config.effectIndex = 8;
    config.reserved[0] = 0;
    if (voiceService.start(voiceDevice, &config, &voiceCallbacks) < 0)
        return StreamFailure;
    voiceService.enable(1);
    voiceActive = 1;
    voiceRegistered = 0;
    voiceDisabled = 0;
    if (localAccount.user.low | localAccount.user.high) {
        if (!(localAccount.user.flags & AccountVoiceBlocked)) {
            voiceService.registerLocal(onlinePort);
            voiceRegistered = 1;
        } else {
            voiceDisabled = 1;
        }
    }
    if (voiceState() == VoiceNoHeadset && !voiceDisabled) {
        speakerOutput = 1;
        voiceService.routeToSpeakers(onlinePort, 1);
    }
    return 0;
}
