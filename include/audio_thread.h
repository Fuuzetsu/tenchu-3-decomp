#pragma once

struct AudioLock {
    unsigned section[7];
    AudioLock();
    ~AudioLock();
    void enter();
    void leave();
};

class AudioTimer {
public:
    unsigned start, ticks, rate;
    int interval;
    float remainder;
    unsigned next;
    float fraction;
    unsigned maxLag, measured, samples, windowStart;

    AudioTimer();
    ~AudioTimer();
    void setRate(unsigned hz);
    unsigned elapsed();
    unsigned delay();
    bool poll();
    void reset();
    unsigned frequency();
};

namespace ayachi {
class CannotCreateThreadException {};
}

class AudioService;

class AudioThread {
public:
    AudioLock guard;
    bool active;
    int handle;
    unsigned id;

    AudioThread();
    virtual ~AudioThread();
    virtual void run() = 0;
    static unsigned __stdcall entry(void *context);
    bool setPriority(int priority);
};

class MixerThread : public AudioThread {
public:
    AudioService *owner;
    AudioTimer timer;

    MixerThread(AudioService *service, unsigned rate);
    ~MixerThread();
    void run();
};

class AudioService {
public:
    AudioLock guard;
    bool active, quitting;
    AudioThread *thread;
    unsigned unknown28, frequency;

#ifdef __GNUC__
    AudioService() = default;  // Fixtures can model the mixer without starting a thread.
#endif
    AudioService(unsigned rate);
    virtual ~AudioService();
    virtual void service() = 0;
    void lock();
    void unlock();
    bool setPriority(int priority);
};
