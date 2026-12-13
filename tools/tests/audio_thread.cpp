#include "audio_thread.h"
#include "file_api.h"
#include <cassert>

static unsigned now, sleeps, locks, joined, closed;
static bool fail;
static void *context;
static unsigned (*entry)(void *);

unsigned sessionMilliseconds() { return now; }

extern "C" void RtlInitializeCriticalSection(void *) {}
extern "C" void RtlEnterCriticalSection(void *) { ++locks; }
extern "C" void RtlLeaveCriticalSection(void *) { assert(locks-- == 1); }
extern "C" void Sleep(unsigned millis)
{
    assert(!locks && (millis == 33 || millis == 34));
    ++sleeps;
    now += millis;
}
extern "C" int CreateThread(void *, unsigned stack, unsigned (*callback)(void *),
                            void *arg, unsigned flags, unsigned *id)
{
    assert(!stack && !flags);
    if (fail)
        return 0;
    *id = 6;
    context = arg;
    entry = callback;
    return 12;
}
extern "C" int SetThreadPriority(int thread, int priority)
{
    assert(thread == 12);
    return priority == 1 ? 2 : 0;
}
extern "C" unsigned WaitForSingleObject(int thread, unsigned timeout)
{
    assert(!locks && thread == 12 && timeout == (unsigned)WaitForever);
    ++joined;
    return 0;
}
extern "C" int CloseHandle(int thread)
{
    assert(thread == 12 && joined > closed);
    ++closed;
    return 1;
}

struct Service : AudioService {
    int calls;
    Service() : AudioService(30), calls(0) {}
    void service() override
    {
        assert(!locks && active);
        if (++calls == 4)
            quitting = true;
    }
};

int main()
{
    now = 0xfffffff0u;
    AudioTimer clock;
    assert(clock.frequency() == 60 && clock.poll() && clock.delay() == 16);
    assert(!clock.poll());
    for (unsigned i = 2; i <= 120; ++i) {
        now += clock.delay();
        assert(clock.poll() && clock.ticks == i);
        unsigned expected = i * 1000 / 60;
        assert(clock.next <= expected && clock.next + 1 >= expected);
    }
    unsigned before = clock.elapsed();
    now += 1500;
    assert(clock.poll() && clock.next > before + 1500 && clock.delay() <= 17);
    now += 200;
    assert(!clock.delay() && clock.next == clock.elapsed());
    clock.setRate(0);
    assert(clock.rate == 60);

    now = 0;
    {
        Service mixer;
        assert(mixer.active && !mixer.quitting && mixer.thread->active && mixer.thread->id == 6);
        assert(mixer.setPriority(1) && !mixer.setPriority(0));
        // Drive the registered callback synchronously with a controllable clock.
        assert(entry(context) == 1);
        assert(!mixer.active && !mixer.thread->active && mixer.frequency == 30);
        assert(sleeps == 4 && now == 133 && !locks);
    }
    assert(joined == 1 && closed == 1);

    fail = true;
    try {
        Service unavailable;
        assert(false);
    } catch (const ayachi::CannotCreateThreadException &) {
        assert(joined == 1 && closed == 1 && !locks);
    }
}
