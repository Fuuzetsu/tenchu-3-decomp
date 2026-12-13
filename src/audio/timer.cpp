#include "audio_thread.h"

extern "C" float modff(float value, float *integer);
unsigned sessionMilliseconds();

AudioTimer::AudioTimer()
{
    ticks = 0;
    rate = 60;
    start = sessionMilliseconds();
    maxLag = 10;
    next = elapsed();
    fraction = 0.0f;
    measured = rate;
    samples = 0;
    windowStart = elapsed();
    ticks = 0;
    setRate(60);
}

AudioTimer::~AudioTimer()
{
}

void AudioTimer::setRate(unsigned hz)
{
    if (hz <= 0)
        return;
    rate = hz;
    float whole;
    remainder = modff(1000.0f / rate, &whole);
    interval = (int)whole;
    measured = rate;
    samples = 0;
    windowStart = elapsed();
}

unsigned AudioTimer::elapsed()
{
    return sessionMilliseconds() - start;
}

void AudioTimer::reset()
{
    next = elapsed();
}

unsigned AudioTimer::delay()
{
    unsigned now = elapsed();
    if (now >= next) {
        reset();
        return 0;
    }
    return next - now;
}

bool AudioTimer::poll()
{
    unsigned now = elapsed();
    if (now - windowStart >= 1000) {
        measured = samples;
        samples = 0;
        windowStart += 1000;
    }
    if (now < next)
        return false;
    if ((now - next) / interval > maxLag)
        reset();
    ++samples;
    ++ticks;
    next += interval;
    fraction += remainder;
    float carry;
    fraction = modff(fraction, &carry);
    next += (unsigned)carry;
    return true;
}

unsigned AudioTimer::frequency()
{
    return measured;
}
