#include "friend_menu.h"
#include "linkage.h"
#include "lobby_results.h"

DATA_SECTION void *friendEnumeration = 0;
DATA_SECTION unsigned localMenuButtons = 0;

int startFriendEnumeration()
{
    int status = 0;
    status = XOnlineFriendsEnumerate(onlinePort, 0, &friendEnumeration);
    return status;
}

void stopFriendEnumeration()
{
    if (friendEnumeration)
        XOnlineFriendsEnumerateFinish(friendEnumeration);
    if (friendEnumeration) {
        XOnlineTaskClose(friendEnumeration);
        friendEnumeration = 0;
    }
}

LobbyPanelTask *openFeedback(int *result, int index)
{
    LobbyPanelTask *task = (LobbyPanelTask *)createTask(updateFeedback, 30005,
                                                       sizeof(LobbyPanelTask), "LMain");
    task->result = result;
    task->phase = 0;
    task->player = index;
    return task;
}

LobbyPanelTask *confirmFeedback(int *answer, int index, int category)
{
    if (category < 2) {
        *answer = 2;
        return 0;
    }
    LobbyPanelTask *task = (LobbyPanelTask *)createTask(updateFeedbackConfirmation, 30006,
                                                       sizeof(LobbyPanelTask), "LMain");
    task->result = answer;
    task->phase = 0;
    task->player = index;
    task->category = category;
    return task;
}

LobbyPanelTask *startFeedback(int index, int category)
{
    LobbyPanelTask *task = (LobbyPanelTask *)createTask(updateFeedbackRequest, 30006,
                                                       sizeof(LobbyPanelTask), "LMain");
    task->phase = 0;
    task->player = index;
    task->category = category;
    return task;
}

void updateFeedbackRequest(void *data)
{
    LobbyPanelTask *task = (LobbyPanelTask *)data;
    int status = 0;
    switch (task->phase) {
    case 0:
        submitPlayerFeedback(task->player, task->category, &task->handle);
        ++task->phase;
        break;
    case 1:
        status = XOnlineTaskContinue(task->handle);
        if (status)
            ++task->phase;
        break;
    case 2:
        if (task->handle) {
            XOnlineTaskClose(task->handle);
            task->handle = 0;
        }
        break;
    }
}

LobbyPanelTask *confirmRemoveFriend(int *result, int index)
{
    LobbyPanelTask *task = (LobbyPanelTask *)createTask(updateRemoveConfirmation, 30005,
                                                       sizeof(LobbyPanelTask), "LMain");
    task->result = result;
    task->phase = 0;
    task->player = index;
    task->user = friends[task->player].user;
    return task;
}

LobbyPanelTask *confirmBlockFriend(int *result, int index)
{
    LobbyPanelTask *task = (LobbyPanelTask *)createTask(updateBlockConfirmation, 30005,
                                                       sizeof(LobbyPanelTask), "LMain");
    task->result = result;
    task->phase = 0;
    task->player = index;
    task->user = friends[task->player].user;
    return task;
}
