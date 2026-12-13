#include "actor_sound.h"
#include "linkage.h"

DATA_SECTION unsigned short reverbPlayers = 0;

extern DATA_SECTION const AudioEnvironment dryRoom = {
    -10000, -10000, 0, 1, 1, -10000, 0, -10000, 0, 0, 0, 5000
};
extern DATA_SECTION const AudioEnvironment pipeRoom = {
    -1000, -1000, 0, 2.81f, 0.14f, 429, 0.014f, 648, 0.021f, 80, 60, 5000
};
extern DATA_SECTION const AudioEnvironment defaultRoom = {
    -1000, -100, 0, 1.49f, 0.83f, -2602, 0.007f, 200, 0.011f, 100, 100, 5000
};

void updateReverb(unsigned short player, const Vec4 *position)
{
    const AudioEnvironment *room = &dryRoom;
    switch (currentStage) {
    case 0:
        if (position->x < 1700 && position->x > 200 &&
            position->z < -7854 && position->z > -11901 && position->y > -1300) {
            reverbPlayers |= player;
            room = &pipeRoom;
            break;
        }
        if (position->x < 6500 && position->x > 3200 &&
                   position->z < -100 && position->z > -2050 && position->y > -1600) {
            room = &pipeRoom;
            reverbPlayers |= player;
            break;
        }
        if (position->x < 9600 && position->x > 8400 &&
                   position->z < -4660 && position->z > -7400 && position->y > -800) {
            room = &pipeRoom;
            reverbPlayers |= player;
            break;
        }
        if (reverbPlayers & player) {
            reverbPlayers &= ~player;
        }
        break;
    case 1:
        if (position->x < 10210 && position->x > 6600 &&
            position->z < -13110 && position->z > -17210 && position->y > -1500) {
            room = &defaultRoom;
            reverbPlayers |= player;
        } else {
            if (reverbPlayers & player)
                reverbPlayers &= ~player;
        }
        break;
    case 4:
    case 10:
    case 12:
        room = &defaultRoom;
        reverbPlayers |= player;
        break;
    case 13:
        if (position->y > -290) {
            room = &defaultRoom;
            reverbPlayers |= player;
        } else {
            if (reverbPlayers & player)
                reverbPlayers &= ~player;
        }
        break;
    default:
        if (reverbPlayers & player)
            reverbPlayers &= ~player;
    }
    gameAudio->setEnvironment(*room);
}

Actor *nearestListener(unsigned short *mask, const Vec4 *source)
{
    Actor *player = 0;
    int players = 0;
    Actor *firstActor = playerActors[0];
    if (firstActor) {
        players += 1;
        updateReverb(1, &firstActor->position);
    }
    Actor *secondActor = playerActors[1];
    if (secondActor) {
        players += 2;
        updateReverb(2, &secondActor->position);
    }
    switch (players) {
    case 0:
        *mask = 0;
        reverbPlayers &= ~3;
        break;
    case 1:
        player = firstActor;
        *mask = 1;
        break;
    case 2:
        player = secondActor;
        *mask = 2;
        break;
    case 3:
        float distance1 = distanceSquared(&firstActor->position, source);
        float distance2 = distanceSquared(&secondActor->position, source);
        if (distance1 > distance2) {
            player = secondActor;
            *mask = 2;
        } else {
            player = firstActor;
            *mask = 1;
        }
        break;
    }
    return player;
}
