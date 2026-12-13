#include "audio.h"
#include "audio_api.h"
#include "screen.h"

EffectSlot::EffectSlot()
{
    sound = 0;
    id = 0xffff;
    channel = 0xffff;
}

void EffectSlot::stop()
{
    if (sound)
        sound->stop();
    sound = 0;
    id = 0xffff;
    channel = 0xffff;
}

bool EffectSlot::active()
{
    return sound != 0;
}

bool GameAudio::findFreeSlot(int *slot)
{
    int i, index;
    for (i = 0; i < EffectChannels; ++i) {
        index = (i + nextSlot) % EffectChannels;
        if (!effects[index].active()) {
            *slot = index;
            // Advance the search origin by one even if we skipped busy slots.
            nextSlot = (nextSlot + 1) % EffectChannels;
            return true;
        }
    }
    return false;
}

bool GameAudio::findChannel(int channel, int *slot)
{
    for (int i = 0; i < EffectChannels; ++i) {
        if (effects[i].active() && effects[i].channel == channel) {
            *slot = i;
            return true;
        }
    }
    return findFreeSlot(slot);
}

SoundEffect *GameAudio::startEffect(unsigned short id, bool loop, bool spatial)
{
    int index = 0;
    if (!findFreeSlot(&index))
        return 0;

    unsigned short key;
    SoundBank *soundBank = selectBank(id, &key);
    if (soundBank) {
        soundBank->getSound(&effects[index].sound, sampleIndex(key), 0);
        if (effects[index].sound) {
            effects[index].sound->play(loop, 0);
            effects[index].sound->setSpatial(spatial);
            effects[index].id = id;
        }
    }

    SoundEffect *result = effects[index].sound;
    return result;
}

SoundEffect *GameAudio::startChannel(unsigned short id, int channel, bool loop, bool spatial)
{
    int index = 0;
    if (!findChannel(channel, &index))
        return 0;
    if (channel >= EffectChannels || channel < 0)
        return 0;
    if (effects[index].active())
        effects[index].stop();

    unsigned short key;
    SoundBank *soundBank = selectBank(id, &key);
    if (soundBank) {
        soundBank->getSound(&effects[index].sound, sampleIndex(key), 0);
        if (effects[index].sound) {
            effects[index].sound->play(loop, 0);
            effects[index].sound->setSpatial(spatial);
            effects[index].id = id;
            effects[index].channel = channel;
        }
    }

    SoundEffect *result = effects[index].sound;
    return result;
}

bool GameAudio::stopEffect(unsigned short id)
{
    bool stopped = false;
    for (int i = 0; i < EffectChannels; ++i) {
        if (effects[i].active() && effects[i].id == id) {
            effects[i].stop();
            stopped = true;
        }
    }
    return stopped;
}

bool GameAudio::stopChannel(int channel)
{
    bool stopped = false;
    for (int i = 0; i < EffectChannels; ++i) {
        if (effects[i].active() && effects[i].channel == channel) {
            effects[i].stop();
            stopped = true;
        }
    }
    return stopped;
}

void GameAudio::stopBank(SoundBank *bank)
{
    for (int i = 0; i < EffectChannels; ++i) {
        if (effects[i].active() && effects[i].sound->bank() == bank)
            effects[i].stop();
    }
}

void GameAudio::clearEffects()
{
    mixer->clearEffects();
    for (int i = 0; i < EffectChannels; ++i) {
        effects[i].sound = 0;
        effects[i].id = 0xffff;
        effects[i].channel = 0xffff;
    }
}

int GameAudio::fadeEffects(int rate)
{
    int frames = (gameFlags & Timing50Hz) ? 50 : 60;
    int time = MaxVolume / rate * 1000 / frames;
    for (int channel = 0; channel < EffectChannels; ++channel) {
        if (effects[channel].active() && effects[channel].id >= 4000 && effects[channel].id < 5000)
            effects[channel].sound->fade(time);
    }
    return 0;
}

int playEffect(unsigned short id, unsigned char source)
{
    return playStereoEffect(id, MaxVolume, MaxVolume, source);
}

int stopEffect(unsigned short id)
{
    return gameAudio->stopEffect(id);
}

int playStereoEffect(unsigned short id, unsigned short left, unsigned short right, unsigned char source)
{
    if (!left && !right)
        return 1;
    recordEffect(id, source);
    SoundEffect *sound = gameAudio->startEffect(id, false, false);
    int pan;
    if (sound) {
        sound->setLevel(channelAttenuation(left > right ? left : right));
        pan = (right - left) * 6400 / (left > right ? left : right);
        sound->setPan(pan);
    }
    return 1;
}

int playOnChannel(unsigned short id, unsigned char channel)
{
    gameAudio->startChannel(id, channel, false, false);
    return 1;
}

int stopChannel(unsigned char channel)
{
    return gameAudio->stopChannel(channel);
}

// Both fixed-channel paths use the left input alone to set the level.
int playChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    if (!left && !right)
        return 1;
    SoundEffect *sound = gameAudio->startChannel(id, channel, false, false);
    int pan;
    if (sound) {
        sound->setLevel(channelAttenuation(left));
        pan = (right - left) * 6400 / (left > right ? left : right);
        sound->setPan(pan);
    }
    return 1;
}

int loopChannelEffect(unsigned short id, unsigned char channel, unsigned short left, unsigned short right)
{
    if (!left && !right)
        return 1;
    SoundEffect *sound = gameAudio->startChannel(id, channel, true, false);
    int pan;
    if (sound) {
        sound->setLevel(channelAttenuation(left));
        pan = (right - left) * 6400 / (left > right ? left : right);
        sound->setPan(pan);
    }
    return 1;
}

int playFixedEffect(unsigned short id, unsigned short channel, unsigned short left, unsigned short right)
{
    return playChannelEffect(id, (unsigned char)channel, left, right);
}

void resetEffects()
{
    gameAudio->clearEffects();
    gameAudio->startAt(79, 0, 0, 0, true, false);
}

int checkEffectVolumes(unsigned short left, unsigned short right, unsigned short other)
{
    if (!(left + right + other))
        resetEffects();
    return 1;
}

void GameAudio::updateEffects()
{
    for (int i = 0; i < EffectChannels; ++i) {
        if (effects[i].active() && !effects[i].sound->playing())
            effects[i].stop();
    }
}
