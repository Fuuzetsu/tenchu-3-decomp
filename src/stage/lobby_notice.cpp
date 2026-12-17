#include "lobby_display.h"
#include "application.h"
#include "debug_text.h"
#include "friends.h"
#include "input.h"
#include "linkage.h"
#include "packet_api.h"
#include "save_task.h"

extern "C" unsigned __stdcall XGetLaunchInfo(unsigned *type, LaunchData *data);
extern "C" int __stdcall requestTitleUpdate(unsigned reason);

DATA_SECTION unsigned localPressedButtons = 0;

enum NoticeAction {
    DismissNotice = 10, ConfirmNotice = 11,
    CancelLogin = 110, RetryLogin = 111, ContinueLogin = 112,
    SkipMessage = 115, ReturnToLobby = 300
};

LobbyNoticeTask *openLobbyNotice(int *result, LobbyNotice notice)
{
    LobbyNoticeTask *task = (LobbyNoticeTask *)createTask(updateLobbyNotice, 30010,
                                                        sizeof(LobbyNoticeTask), "LMain");
    task->result = result;
    task->phase = 0;
    task->notice = notice;
    holdFade = 1;
    if (notice.code != 0x8000)
        menuRepeatBlocked = 0;
    return task;
}

#define FINISH_NOTICE(answer)              \
    {                                      \
        *current->result = answer;          \
        current->phase = 1000;              \
    }

void updateLobbyNotice(void *data)
{
    LobbyNoticeTask *current = (LobbyNoticeTask *)data;
    SpritePacket *sprite;
    unsigned controls, launchType;
    LaunchData launchInfo;
    if (*current->result == 1)
        current->phase = 1000;
    if (menuRepeatBlocked)
        controls = localPressedButtons;
    else
        controls = pressedButtons[0];
    switch (current->phase) {
    case 0:
        openLobbyDialog(0, 5);
        ++current->phase;
        break;
    case 1:
        if (drawLobbyDialog(5)) {
            buildSprite(&current->sprites[current->count++], &lobbyDialogLayouts[current->notice.layout]);
            if (current->notice.code == 0x8004)
                buildSprite(&current->sprites[current->count++], &lobbyDialogLayouts[InviteTitlePanel]);
            if (current->notice.firstPrompt != -1)
                buildSprite(&current->sprites[current->count++], &lobbyPrompts[current->notice.firstPrompt]);
            if (current->notice.secondPrompt != -1)
                buildSprite(&current->sprites[current->count++], &lobbyPrompts[current->notice.secondPrompt]);
            if (current->notice.thirdPrompt != -1)
                buildSprite(&current->sprites[current->count++], &lobbyPrompts[current->notice.thirdPrompt]);
            current->phase = 10;
        }
        break;
    case 10:
        switch (current->notice.code) {
        case 0x80151000:
        case 0x80151001:
        case 0x80151004:
        case 0x8008:
            if (controls & ButtonB)
                FINISH_NOTICE(CancelLogin)
            if (controls & ButtonA)
                launchDashboard(6);
            break;
        case 0x80151006:
            if (controls & ButtonB)
                FINISH_NOTICE(CancelLogin)
            if (controls & ButtonA)
                launchDashboard(8);
            break;
        case 0x80151005:
            if (controls & ButtonA)
                FINISH_NOTICE(RetryLogin)
            break;
        case 0x80151003:
            if (controls & ButtonB)
                FINISH_NOTICE(CancelLogin)
            if (controls & ButtonA)
                FINISH_NOTICE(ContinueLogin)
            break;
        case 0x80151002:
            if (controls & ButtonB)
                FINISH_NOTICE(RetryLogin)
            if (controls & ButtonA) {
                XGetLaunchInfo(&launchType, &launchInfo);
                requestTitleUpdate(launchInfo.reason);
            }
            break;
        case 0x1512f0:
            if (controls & ButtonB)
                FINISH_NOTICE(SkipMessage)
            if (controls & ButtonA)
                launchDashboard(8);
            break;
        case 0x80151200:
            if (controls & ButtonA)
                launchDashboard(8);
            break;
        case 0x80155100:
            if (controls & ButtonA)
                FINISH_NOTICE(ReturnToLobby)
            break;
        case 0x8000:
        case 0x8001:
        case 0x8005:
            if (controls & ButtonB)
                FINISH_NOTICE(DismissNotice)
            if (controls & ButtonA)
                FINISH_NOTICE(ConfirmNotice)
            break;
        case 0x8002: {
            char title[32];
            getInviteTitle(title);
            drawColoredText(80, 69, title, 7, 0x80326480);
            if (controls & ButtonB)
                FINISH_NOTICE(DismissNotice)
            break;
        }
        case 0x8003: {
            char title[32];
            getInviteTitle(title);
            drawColoredText(80, 69, title, 7, 0x80326480);
            if (controls & ButtonB)
                FINISH_NOTICE(DismissNotice)
            if (controls & ButtonA)
                FINISH_NOTICE(ConfirmNotice)
            break;
        }
        case 0x8004: {
            char title[32];
            getInviteTitle(title);
            drawColoredText(80, 69, title, 7, 0x80326480);
            if (controls & ButtonB)
                FINISH_NOTICE(DismissNotice)
            if (controls & ButtonA)
                FINISH_NOTICE(ConfirmNotice)
            break;
        }
        case 0x8006:
            if (controls & ButtonA)
                FINISH_NOTICE(ConfirmNotice)
            break;
        case 0x8007:
            if (controls & ButtonB)
                FINISH_NOTICE(DismissNotice)
            if (controls & ButtonA)
                FINISH_NOTICE(ConfirmNotice)
            break;
        }
        break;
    case 1000:
        if (!*current->result)
            *current->result = DismissNotice;
        destroyTask(current);
        return;
    }

    if (drawLobbyDialog(5)) {
        for (int i = 0; i < current->count; ++i) {
            sprite = &current->sprites[i];
            packetCursor = setPacketTexture(packetCursor, sprite->texture);
            packetCursor = setPacketBlend(packetCursor, 68);
            packetCursor = submitSprite(packetCursor, sprite);
        }
    }
}

#undef FINISH_NOTICE
