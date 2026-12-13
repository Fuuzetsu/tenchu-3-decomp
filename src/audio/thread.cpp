#include "audio_thread.h"
#include "file_api.h"

extern "C" int __stdcall SetThreadPriority(int thread, int priority);
extern "C" void __stdcall Sleep(unsigned milliseconds);

AudioService::AudioService(unsigned rate)
{
    unknown28 = 0;
    active = true;
    quitting = false;
    thread = new MixerThread(this, rate);
}

AudioService::~AudioService()
{
    delete thread;
}

bool AudioService::setPriority(int priority)
{
    return thread->setPriority(priority);
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4800)  // This implicit conversion emits SETNE in VC7.1.
#endif
bool AudioThread::setPriority(int priority)
{
    return SetThreadPriority(handle, priority);
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

MixerThread::MixerThread(AudioService *service, unsigned rate)
{
    timer.setRate(rate);
    owner = service;
}

AudioThread::AudioThread()
{
    active = true;
    handle = CreateThread(0, 0, entry, this, 0, &id);
    if (!handle)
        throw ayachi::CannotCreateThreadException();
}

AudioThread::~AudioThread()
{
    WaitForSingleObject(handle, WaitForever);
    CloseHandle(handle);
}

unsigned __stdcall AudioThread::entry(void *context)
{
    AudioThread *thread = (AudioThread *)context;
    thread->run();
    thread->active = false;
    return 1;
}

void MixerThread::run()
{
    while (true) {
        while (!timer.poll()) {
            unsigned milliseconds = timer.delay();
            Sleep(milliseconds);
        }
        owner->lock();
        owner->frequency = timer.frequency();
        if (owner->quitting == true)
            break;
        owner->unlock();
        owner->service();
    }
    owner->active = false;
    owner->unlock();
}

MixerThread::~MixerThread()
{
    owner->lock();
    owner->quitting = true;
    owner->unlock();
}
