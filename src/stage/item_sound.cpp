#include "actor_events.h"
#include "item_manager.h"
#include "screen.h"

int playItemSound(CollisionBody *source, unsigned short sound, short channel, short delay)
{
    if (itemManager && !itemManager->soundDelay[channel]) {
        playActorSound(sound, source);
        itemManager->soundDelay[channel] = gameFlags & Timing50Hz ? delay * 50 / 60 : delay;
        return 1;
    }
    return 0;
}

void setItemEffect(short duration, void *source)
{
    if (itemManager) {
        itemManager->time = duration;
        itemManager->timedSource = source;
    }
}

short itemEffectActive()
{
    short left = 0;
    if (itemManager)
        left = itemManager->time;
    return left;
}

int itemAlertSoundActive()
{
    int active = 0;
    if (itemManager)
        active = itemManager->flags & 0x8000;
    return active;
}

int playItemAlert(CollisionBody *source, short alternate)
{
    unsigned short ids[] = {0xd8f, 0xd90, 0xd91};
    short cooldowns[] = {40, 100, 100};
    short slot;
    if (itemManager) {
        slot = alternate ? 5 : 4;
        if (!itemManager->soundDelay[slot]) {
            itemManager->flags = randomBelow(3);
            playItemSound(source, ids[itemManager->flags], slot, cooldowns[itemManager->flags]);
            itemManager->flags |= 0x8000;
            return 1;
        }
    }
    return 0;
}
