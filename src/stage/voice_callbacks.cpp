#include "voice_chat.h"
#include "linkage.h"

DATA_SECTION SessionVoiceCallbacks voiceCallbacks;

SessionVoiceCallbacks::SessionVoiceCallbacks()
{
}

int __stdcall SessionVoiceCallbacks::headsetChanged(unsigned port, int event)
{
    if (event == 0) {
        if (voiceMode == VoiceOnSpeakers)
            voiceMode = VoiceOnHeadset;
        headsetConnected = 1;
        updateVoiceChat();
    } else if (event == 1) {
        headsetConnected = 0;
        updateVoiceChat();
        voiceService.setMode(onlinePort, defaultVoiceMode);
    }
    return 0;
}

// The game installs six callbacks. Only capture and headset events
// do work. The other four return E_NOTIMPL, two with identical code.
enum { NotImplemented = (int)0x80004001 };
int __stdcall SessionVoiceCallbacks::unused2(unsigned, unsigned, void *)
{
    return NotImplemented;
}
int __stdcall SessionVoiceCallbacks::unused3(unsigned, unsigned, unsigned, void *)
{
    return NotImplemented;
}
int __stdcall SessionVoiceCallbacks::unused4(unsigned, unsigned, void *)
{
    return NotImplemented;
}
int __stdcall SessionVoiceCallbacks::unused5(unsigned)
{
    return NotImplemented;
}
