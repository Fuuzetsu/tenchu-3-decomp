#include "voice_chat.h"
#include "linkage.h"

extern "C" void *memcpy(void *dest, const void *src, unsigned size);
extern "C" void *memset(void *dest, int value, unsigned size);

DATA_SECTION int voiceDisabled = 0;

int __stdcall SessionVoiceCallbacks::queueVoice(unsigned port, unsigned size, unsigned char *data)
{
    if (voiceDisabled)
        return 0;
    VoiceMessage *message = (VoiceMessage *)sessionRecords.data();
    message->records[message->count].user = localAccount.user;
    memcpy(message->records[message->count].data, data, size);
    ++message->count;
    if (message->count == 5)
        sendSessionRecords();
    return 0;
}

void sendVoiceStatus(int status)
{
    int sent;
    SessionPacket packet(SessionStatus);
    StatusMessage *message = (StatusMessage *)packet.data();
    message->status = status;
    message->sender = localAccount.user;
    memset(&message->other, 0, sizeof(message->other));
    sent = sendSessionPacket(&packet, 0);
}
