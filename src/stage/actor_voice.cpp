#include "actor_events.h"
#include "audio.h"
#include "controller.h"

void playActorVoice(Actor *actor, int voice)
{
    int variant = 0;
    unsigned short *entry = 0;
    entry = actor->type->voices;
    if (!entry)
        return;
    if ((unsigned)voice < 8) {
        if (stageActors.voiceCooldowns[voice] > 0)
            return;
        stageActors.voiceCooldowns[voice] = (short)(randomBelow(90) + 90);
    }
    switch (voice) {
    default:
        entry += (randomInt() & 3) + voice * 4;
        break;
    case 0: case 1:
        switch (actor->type->character) {
        default:
            entry += (randomInt() & 3) + voice * 4;
            break;
        case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 53:
        case 108: case 109: case 110:
            if (actor->enemyTarget->category != 4) {
                variant = randomBelow(100);
                if (variant > 70)
                    variant = 0;
                else if (variant > 30)
                    variant = 1;
                else
                    variant = 2;
                entry += variant + voice * 4;
            } else
                entry += (randomInt() & 1) + voice * 4 + 1;
        }
        break;
    case 3: case 20:
        if (actor->enemyTarget->category != 3)
            entry += (randomInt() & 1) + voice * 4;
        else
            entry += (randomInt() & 1) + voice * 4 + 2;
    }
    if (*entry != 0xffff) {
        if (actor->category >= 9000 && actor->category <= 9200) {
            if (onlineSessionActive() && isSessionHost())
                playActorSound(*entry, actor);
            else
                playEffect(*entry, 0);
        } else
            playActorSound(*entry, actor);
    }
}
