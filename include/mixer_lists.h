#pragma once

class MusicStream;
class SoundEffect;

// Views of the VC7.1 map, deques and queue used by the mixer. Only the
// stream and effect objects belong to the game.
struct SoundSlot {
    SoundEffect *effect;
    unsigned char slot;
    SoundSlot(SoundEffect *const &effect, const unsigned char &slot);
};

struct EffectEntry {
    SoundEffect *const effect;
    unsigned char slot;
    EffectEntry(const SoundSlot &pair);
};

struct EffectIterator {
    EffectEntry *item;
    EffectIterator(EffectEntry *entry);
    EffectIterator &operator++();
    bool operator==(const EffectIterator &other) const;
    bool operator!=(const EffectIterator &other) const;
    EffectEntry *operator->() const;
    EffectEntry &operator*() const;
};

struct InsertResult {
    EffectIterator entry;
    bool inserted;
};

struct EffectMap {
    unsigned char storage[12];
    EffectMap();
    ~EffectMap();
    unsigned size() const;
    EffectIterator begin();
    EffectIterator end();
    EffectIterator erase(EffectIterator position);
    EffectIterator find(SoundEffect *const &effect);
    InsertResult insert(const EffectEntry &entry);
};

struct MusicIterator {
    void *queue;
    unsigned offset;
    MusicIterator(void *list, unsigned index);
    MusicIterator &operator++();
    bool operator==(const MusicIterator &other) const;
    bool operator!=(const MusicIterator &other) const;
    MusicStream *&operator*() const;
};

struct MusicQueue {
    unsigned char storage[20];
    MusicQueue();
    ~MusicQueue();
    MusicIterator begin();
    MusicIterator end();
    MusicIterator erase(MusicIterator position);
    void push_back(MusicStream *const &stream);
};

MusicIterator findStream(MusicIterator first, MusicIterator last, MusicStream *const &stream);

struct FreeSoundSlots {
    unsigned char storage[20];
    FreeSoundSlots();
    ~FreeSoundSlots();
    unsigned size() const;
    unsigned char &front();
    void pop();
    void push(const unsigned char &slot);
};
