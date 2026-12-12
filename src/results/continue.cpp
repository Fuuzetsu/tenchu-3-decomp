#include "audio.h"
#include "continue.h"
#include "fade.h"
#include "linkage.h"
#include "packet_api.h"

DATA_SECTION SpriteLayout continueMessage =
    {192, 176, 0x04ffffff, 256, 0, 256, 96, 14, 0x80808080, EnableBlend};

ContinuePrompt *startContinue(int *result)
{
    ContinuePrompt *prompt = (ContinuePrompt *)createTask(initContinue, -1, sizeof(ContinuePrompt), "Continue");
    prompt->step = 0;
    prompt->choice = 0;
    prompt->unknown3e = 0;
    prompt->unknown40 = 0;
    prompt->result = result;
    controlLocks |= 8;
    return prompt;
}

void initContinue(void *task)
{
    ContinuePrompt *prompt = (ContinuePrompt *)task;
    switch (prompt->step) {
    case 0:
        timerFlags |= 1;
        controlLocks |= 7;
        startFade(30, ToHalfBlack);
        buildSprite(&prompt->message, &continueMessage);
        prepareSprite(&prompt->message, 2);
        prompt->message.rgba &= 0xffffff;
        ++prompt->step;
    case 1:
        prompt->step = 0;
        prompt->update = updateContinue;
    }
}

void updateContinue(void *task)
{
    ContinuePrompt *window = (ContinuePrompt *)task;
    Actor *player;
    SpritePacket *display;
    int status;

    switch (window->step) {
    case 0:
        if (!fadeComplete())
            return;
        ++window->step;
        break;
    case 1:
        player = playerActors[0];
        status = 0;
        switch ((unsigned)player->action) {
        case 23:
        case 24:
            if (player->phaseFrame >= 6)
                status = 1;
            break;
        default:
            status = 1;
        }
        if (!status)
            break;
        ++window->step;
    case 2:
        window->message.rgba += 0x10000000;
        if ((window->message.rgba >> 24) < 0xf0)
            break;
        window->message.rgba = (window->message.rgba & 0xffffff) | 0xff000000;
        ++window->step;
        break;
    case 3:
        if (pressedButtons[0] & confirmButton) {
            playChannelEffect(39, 2, MaxVolume, MaxVolume);
            window->choice = 1;
            window->step = 120;
        } else if (pressedButtons[0] & cancelButton) {
            playChannelEffect(38, 2, MaxVolume, MaxVolume);
            window->choice = 2;
            window->step = 100;
        }
        break;
    case 100:
        status = musicState();
        if (status == MusicPlaying)
            ++window->step;
        else {
            window->step = 110;
            break;
        }
    case 101:
        if (fadeMusic(550))
            ++window->step;
        break;
    case 102:
        if (fadeComplete())
            ++window->step;
        break;
    case 103:
        status = musicState();
        if (status == MusicStopped) {
            window->step = 104;
            break;
        }
        if (status == MusicIdle)
            window->step = 120;
        break;
    case 104:
        if (closeMusic())
            window->step = 120;
        break;
    case 110:
        if (closeMusic())
            ++window->step;
        break;
    case 111:
        if (fadeComplete())
            window->step = 120;
        break;
    case 120:
        timerFlags &= ~1;
        controlLocks &= ~7;
        *window->result = window->choice;
        destroyTask(window);
        return;
    }

    packetCursor = resetPacketBlend(packetCursor);
    display = &window->message;
    packetCursor = setPacketTexture(packetCursor, display->texture);
    packetCursor = submitSprite(packetCursor, display);
    packetCursor = packetState(packetCursor, 0);
}
