#include "draw_queue.h"
#include "mission.h"
#include "movie.h"
#include "packet_api.h"
#include "texture_cache.h"
#include "view.h"

void playOpening(void *data)
{
    Mission *proc = (Mission *)data;
    TexturedPoint points[4];

    switch (proc->phase) {
    case 0:
        changeGameMode(TitleScreen);
        screenEffects &= ~BlendModeMask;
        primaryCamera->farMargin = 0;
        proc->frames = 0;
        ++proc->phase;
    case 1:
        ++proc->phase;
    case 2:
        gameFlags |= 0x1000000;
        storyMovie = 1;
        storyMoviePlaying = 0;
        movieStopRequested = 0;
        ++proc->phase;
        break;
    case 3:
        if (!storyMovie)
            ++proc->phase;
        break;
    case 4:
        if (movieStopRequested) {
            proc->phase = 50;
        } else {
            storyMovie = 4;
            storyMoviePlaying = 0;
            movieStopRequested = 0;
            ++proc->phase;
        }
        break;
    case 5:
        if (!storyMovie)
            ++proc->phase;
        break;
    case 6:
        if (movieStopRequested) {
            proc->phase = 50;
        } else {
            storyMovie = 6;
            storyMoviePlaying = 0;
            movieStopRequested = 0;
            ++proc->phase;
        }
        break;
    case 7:
        if (!storyMovie)
            proc->phase = 50;
        break;
    case 50:
        if (proc->frames < 240) {
            setPacketTexture(0, 73);
            setPacketBlend(0, PacketTranslucent);
            points[0].x = points[2].x = 0;
            points[1].x = points[3].x = 640;
            points[0].y = points[1].y = 0;
            points[2].y = points[3].y = 480;
            points[0].z = points[1].z = points[2].z = points[3].z = 0.55555556f;
            points[0].u = points[2].u = 0;
            points[1].u = points[3].u = 1;
            points[0].v = points[1].v = 0;
            points[2].v = points[3].v = 1;
            points[0].color = points[1].color = points[2].color = points[3].color = 0x80808080;
            drawQueue.screenSprite(points);
            ++proc->frames;
            break;
        }
        textureCache.releaseGroup("ESRB.con");
        ++proc->phase;
        break;
    case 51:
        proc->phase = 100;
        break;
    case 100:
        returnToTitle(data);
        break;
    }
}
