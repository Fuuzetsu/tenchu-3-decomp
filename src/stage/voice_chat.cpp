#include "voice_chat.h"
#include "controller.h"
#include "linkage.h"

DATA_SECTION unsigned microphonePorts = 0;
DATA_SECTION unsigned headphonePorts = 0;
DATA_SECTION int headsetReady = 0;
DATA_SECTION int headsetConnected = 0;
DATA_SECTION int voiceMode = 0;
DATA_SECTION int showPresence = 0;
DATA_SECTION int signedIn = 0;
DATA_SECTION NetworkSessionId hostedSession = {};
DATA_SECTION NetworkSessionId joinedSession = {};

DATA_SECTION VoiceMask voiceMasks[5] = {
    {{-1, -1, -1, -1}},
    {{0.1f, 0.7f, -1, -1}},
    {{0.9f, 0.05f, -1, -1}},
    {{0.31f, 0.65f, -1, -1}},
    {{0.95f, 0.01f, -1, 0.01f}}
};

enum PresenceFlag {
    Online = 1, Playing = 2, VoiceAvailable = 8, Joinable = 16
};

void beginVoiceSession()
{
    *(unsigned short *)sessionRecords.data() = 0;
    recordTimer.restart();
    if (onlineTasksActive) {
        while (!onlineTasks.ready())
            onlineTasks.pump();
    }
    if (voiceState() >= VoiceNoHeadset)
        voiceService.setMode(onlinePort, defaultVoiceMode);
    microphonePorts = XGetDevices(&microphoneType);
    headphonePorts = XGetDevices(&headphoneType);
    if ((microphonePorts & (1 << onlinePort)) && (headphonePorts & (1 << onlinePort)))
        sendVoiceStatus(0);
    else
        sendVoiceStatus(1);
    updateVoiceChat();
    voiceService.setMask(onlinePort, &voiceMasks[0]);
}

unsigned presenceFlags()
{
    unsigned flags = 0;
    if (showPresence == 1) {
        if (sessionHost && hostingLobby)
            flags |= Online | Playing | Joinable;
        else if (onlineSessionActive())
            flags |= Online | Playing;
        else
            flags |= Online;
    }
    if (!voiceDisabled && voiceMode == VoiceOnHeadset) {
        headsetReady = !(localAccount.user.flags & AccountVoiceBlocked) &&
                       (microphonePorts & (1 << onlinePort)) &&
                       (headphonePorts & (1 << onlinePort));
        if (headsetReady && headsetConnected)
            flags |= VoiceAvailable;
    }
    return flags;
}

void updateVoiceChat()
{
    unsigned state = presenceFlags();
    int blocked = onlineTasks.isMuted(onlinePort, peerUser);
    microphonePorts = XGetDevices(&microphoneType);
    headphonePorts = XGetDevices(&headphoneType);
    headsetReady = !(localAccount.user.flags & AccountVoiceBlocked) &&
                   (microphonePorts & (1 << onlinePort)) &&
                   (headphonePorts & (1 << onlinePort));

    if (blocked || voiceDisabled || voiceMode == VoiceOff) {
        if (voiceRegistered) {
            voiceService.unregisterLocal(onlinePort);
            voiceRegistered = 0;
        }
        speakerOutput = 0;
        voiceService.routeToSpeakers(onlinePort, 0);
        sendVoiceStatus(6);
        if (voiceDisabled || voiceMode == VoiceOff) {
            voiceMode = VoiceOff;
            state &= ~VoiceAvailable;
        }
    } else {
        if (!voiceRegistered) {
            voiceService.registerLocal(onlinePort);
            voiceRegistered = 1;
        }
        if (!headsetConnected && voiceMode == VoiceOnHeadset)
            voiceMode = VoiceOnSpeakers;
        if (voiceMode == VoiceOnHeadset) {
            sendVoiceStatus(5);
            speakerOutput = 0;
            voiceService.routeToSpeakers(onlinePort, 0);
        } else if (voiceMode == VoiceOnSpeakers) {
            sendVoiceStatus(4);
            speakerOutput = 1;
            voiceService.routeToSpeakers(onlinePort, 1);
        }
        if (headsetConnected)
            state |= VoiceAvailable;
    }
    if (signedIn) {
        if (isSessionHost())
            XOnlineNotificationSetState(onlinePort, state, hostedSession, 0, 0);
        else
            XOnlineNotificationSetState(onlinePort, state, joinedSession, 0, 0);
    }
}
