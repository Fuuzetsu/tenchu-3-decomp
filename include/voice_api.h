#pragma once

#include "voice_chat.h"

// External voice engine entry points. Names describe the calls made by the game.
struct VoiceChannel {
    unsigned bin;
    int volume;
};
struct VoiceRouting {
    unsigned count;
    VoiceChannel *channels;
};

extern void *secondaryVoiceMode;

extern "C" {
int __stdcall createVoiceEngine(VoiceConfig *config, void **engine);
int __stdcall releaseVoiceEngine(void *engine);
int __stdcall addVoiceMode(void *engine, void *mode);
int __stdcall setVoiceCallbacks(void *engine, VoiceCallbacks *callbacks);
int __stdcall registerLocalVoice(void *engine, unsigned port);
int __stdcall unregisterLocalVoice(void *engine, unsigned port);
int __stdcall getHeadsetStatus(void *engine, unsigned port, unsigned *state);
int __stdcall registerRemoteVoice(void *engine, SessionUser user);
int __stdcall unregisterRemoteVoice(void *engine, SessionUser user);
int __stdcall remoteVoiceActive(void *engine, SessionUser user);
int __stdcall setVoiceRouting(void *engine, SessionUser user, unsigned port, VoiceRouting *routing);
int __stdcall setVoicePriority(void *engine, SessionUser user, unsigned port, unsigned priority);
int __stdcall setVoiceMask(void *engine, unsigned port, VoiceMask *mask);
int __stdcall enableVoice(void *engine, int enabled);
int __stdcall receiveVoice(void *engine, SessionUser user, unsigned char *data, int size);
int __stdcall setVoiceMode(void *engine, unsigned port, void *mode);
int __stdcall processVoice(void *engine);
}
