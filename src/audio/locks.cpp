#include "audio_api.h"

extern "C" {
__declspec(dllimport) void __stdcall RtlInitializeCriticalSection(void *lock);
__declspec(dllimport) void __stdcall RtlEnterCriticalSection(void *lock);
__declspec(dllimport) void __stdcall RtlLeaveCriticalSection(void *lock);
}

AudioLock::AudioLock()
{
    RtlInitializeCriticalSection(section);
}

void AudioLock::enter()
{
    RtlEnterCriticalSection(section);
}

void AudioLock::leave()
{
    RtlLeaveCriticalSection(section);
}

void AudioService::lock()
{
    guard.enter();
}

void AudioService::unlock()
{
    guard.leave();
}

void SoundEffect::lock()
{
    guard.enter();
}

void SoundEffect::unlock()
{
    guard.leave();
}

void MusicStream::lock()
{
    guard.enter();
}

void MusicStream::unlock()
{
    guard.leave();
}

AudioLock::~AudioLock()
{
}
