#include "audio.h"
#include "audio_api.h"
#include "linkage.h"

extern "C" int __stdcall CreateDirectoryA(const char *path, void *attributes);
extern unsigned short gameMode;

DATA_SECTION GameAudio *gameAudio = 0;

const int NoStream = (int)0x80004005;

int GameAudio::initMusic()
{
    CreateDirectoryA("z:\\BGM", 0);
    musicState = MusicIdle;
    return 0;
}

int GameAudio::closeTrack()
{
    if (stream) {
        stream->release();
        stream = 0;
        musicState = MusicIdle;
        track = -1;
    }
    return 0;
}

int GameAudio::playTrack()
{
    if (!stream)
        return NoStream;
    stream->play(loop);
    musicState = MusicPlaying;
    mixer->setMusicLevel(musicLevel);
    return 0;
}

int GameAudio::pauseTrack()
{
    int result;
    if (!stream)
        return NoStream;
    musicState = MusicPaused;
    result = stream->pause();
    return result;
}

int GameAudio::resumeTrack()
{
    int result;
    if (!stream)
        return NoStream;
    musicState = MusicPlaying;
    result = stream->resume();
    return result;
}

int GameAudio::stopTrack()
{
    int result;
    if (!stream)
        return NoStream;
    musicState = MusicStopped;
    result = stream->stop();
    return result;
}

int GameAudio::fadeTrack(int step)
{
    if (stream) {
        fadeStep = step;
        fading = true;
        musicState = MusicFading;
    } else {
        musicState = MusicIdle;
        fading = false;
        fadeAmount = 0;
    }
    return 0;
}

int initMusic()
{
    gameAudio->initMusic();
    return 0;
}

int loadMusic(unsigned short track)
{
    switch (gameAudio->pollTrack()) {
    case 2:
        if (track == gameAudio->currentTrack())
            return 1;
        if (gameAudio->currentTrack() >= 0)
            closeMusic();
        gameAudio->openTrack(track);
        gameAudio->setLoop(false);
        return 0;
    case 0:
        return 0;
    case 1:
        return 1;
    }
    return 0;
}

int loadLoopingMusic(unsigned short track)
{
    switch (gameAudio->pollTrack()) {
    case 2:
        if (track == gameAudio->currentTrack())
            return 1;
        if (gameAudio->currentTrack() >= 0)
            closeMusic();
        gameAudio->openTrack(track);
        gameAudio->setLoop(true);
        return 0;
    case 0:
        return 0;
    case 1:
        return 1;
    }
    return 0;
}

int closeMusic()
{
    gameAudio->closeTrack();
    return 1;
}

int fadeMusic(unsigned short rate)
{
    float fraction = (float)rate / MaxVolume;
    int step = (int)(fraction * 6400.0f);
    gameAudio->fadeTrack(step);
    if (gameMode == 10)
        gameAudio->fadeEffects(rate);
    return 1;
}

int playMusic(unsigned short track)
{
    // The track comparison has no effect. Playback uses the loaded stream.
    if (track != gameAudio->currentTrack()) {
    }
    gameAudio->stopTrack();
    gameAudio->playTrack();
    return 1;
}

int resumeMusic()
{
    gameAudio->resumeTrack();
    return 1;
}

int pauseMusic()
{
    gameAudio->pauseTrack();
    return 1;
}

int GameAudio::getMusicState()
{
    return musicState;
}

int GameAudio::currentTrack()
{
    return track;
}

void GameAudio::setLoop(bool repeat)
{
    loop = repeat;
}

int musicState()
{
    return gameAudio->getMusicState();
}

int GameAudio::pollTrack()
{
    int result = 2;
    switch (loadState) {
    case 2:
        result = 2;
        break;
    case 0:
        if (musicFiles->extractFile(trackNames[track], path.c_str(), 0))
            loadState = 1;
        result = 0;
        break;
    case 1:
        if (stream) {
            stream->release();
            stream = 0;
        }
        do {
            mixer->openStream(path.c_str(), &stream);
        } while (!stream);
        if (stream) {
            musicState = MusicLoading;
            loadState = 2;
        } else {
            musicState = MusicIdle;
            loadState = 2;
            track = -1;
        }
        result = 1;
    }
    return result;
}

void GameAudio::updateTrack()
{
    if (stream) {
        if (fading) {
            fadeAmount -= fadeStep;
            int level = musicLevel + fadeAmount;
            mixer->setMusicLevel(level > -6400 ? level : -6400);
            if (fadeAmount <= -6400) {
                musicState = MusicIdle;
                stream->stop();
                fading = false;
                fadeAmount = 0;
            }
        }
        if (stream->finished() || stream->stopped())
            musicState = MusicStopped;
    }
}
