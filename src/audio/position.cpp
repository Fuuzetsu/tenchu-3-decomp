#include "audio.h"
#include "game_math.h"

void playPositionSound(unsigned short sound, const Vec4 *position)
{
    gameAudio->startAt(sound, -position->x, position->y, position->z, false, true);
}
