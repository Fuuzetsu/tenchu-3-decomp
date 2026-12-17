#pragma once

#include "session_join.h"

struct __declspec(novtable) VoiceCallbacks {
    virtual int __stdcall queueVoice(unsigned port, unsigned size, unsigned char *data) = 0;
    virtual int __stdcall headsetChanged(unsigned port, int event) = 0;
    virtual int __stdcall unused2(unsigned, unsigned, void *) = 0;
    virtual int __stdcall unused3(unsigned, unsigned, unsigned, void *) = 0;
    virtual int __stdcall unused4(unsigned, unsigned, void *) = 0;
    virtual int __stdcall unused5(unsigned) = 0;
};

struct SessionVoiceCallbacks : VoiceCallbacks {
    SessionVoiceCallbacks();
    int __stdcall queueVoice(unsigned port, unsigned size, unsigned char *data);
    int __stdcall headsetChanged(unsigned port, int event);
    int __stdcall unused2(unsigned, unsigned, void *);
    int __stdcall unused3(unsigned, unsigned, unsigned, void *);
    int __stdcall unused4(unsigned, unsigned, void *);
    int __stdcall unused5(unsigned);
};

struct VoiceConfig {
    unsigned localTalkers, remoteTalkers, routes, flags;
    void *effects;
    unsigned effectIndex, reserved[3];
};
struct VoiceMask {
    float parameters[4];
};
struct NetworkSessionId {
    union {
        struct { unsigned low, high; };
        unsigned char bytes[8];
    };
};

enum PresenceFlag {
    Online = 1, Playing = 2, VoiceAvailable = 8, Joinable = 16
};

enum VoiceMode { VoiceOff, VoiceOnSpeakers, VoiceOnHeadset };
enum VoiceState { VoiceNoAccount, VoiceRestricted, VoiceNoHeadset, VoiceHasHeadset };
enum { AccountVoiceBlocked = 0x10000 };

extern "C" {
unsigned __stdcall XGetDevices(void *type);
int __stdcall XOnlineNotificationSetState(unsigned port, unsigned flags, NetworkSessionId id,
                                         unsigned size, void *data);
}

extern unsigned onlinePort, microphonePorts, headphonePorts;
extern int headsetReady, headsetConnected, voiceRegistered, speakerOutput;
extern int voiceMode, showPresence, signedIn;
extern NetworkSessionId hostedSession, joinedSession;
extern void *voiceDevice, *defaultVoiceMode;
extern unsigned char microphoneType, headphoneType;
extern SessionVoiceCallbacks voiceCallbacks;
extern VoiceMask voiceMasks[5];

int startVoiceChat();
int voiceState();
void beginVoiceSession();
unsigned presenceFlags();
void updateVoiceChat();
