#include "friend_menu.h"
#include "debug_text.h"
#include "input.h"
#include "packet_api.h"

FriendList *openFriendList(int *result)
{
    FriendList *task = (FriendList *)createTask(updateFriendList, 30003,
                                               sizeof(FriendList), "LMain");
    task->result = result;
    task->phase = 0;
    return task;
}

#define LIST_ICON(art, dx, dy) \
    label = &current->sprites[current->count++]; \
    buildSprite(label, &friendMenuArt[art]); \
    label->corners[0].x += (dx) << 4; \
    label->corners[1].x += (dx) << 4; \
    label->corners[0].y += (dy) << 4; \
    label->corners[1].y += (dy) << 4

void updateFriendList(void *data)
{
    char buffer[128];
    int screenRow;
    int unused;
    unsigned controls;
    SpritePacket *label;
    int person;
    unsigned buttons;
    FriendList *current = (FriendList *)data;
    unused = 0;

    if (!menuRepeatBlocked) {
        if (current->answer == 11)
            *current->result = current->answer;
        current->phase = 1000;
    }
    buttons = localMenuButtons;
    controls = localPressedButtons;
    switch (current->phase) {
    case 0:
        openLobbyDialog(2, 2);
        current->count = 0;
        current->cursor = 0;
        current->firstRow = 0;
        ++current->phase;
        break;
    case 1:
        current->phase = 10;
        break;
    case 10:
        if (drawLobbyDialog(2)) {
            buildSprite(&current->heading, &friendMenuArt[FriendsHeading]);
            buildSprite(&current->sprites[current->count++], &friendMenuArt[PlayerDetailsTitle]);
            buildSprite(&current->sprites[current->count++], &friendMenuArt[PlayerStatusTitle]);
            if (friendCount > 0u) {
                drawColoredPixelText(314, 64, friends[current->cursor].name, 7, 0x80326480);
                friendLabel(current->cursor, buffer);
                drawColoredText(314, 73, buffer, 7, 0x80326480);
                // The game passes the friend row directly to the recent-player
                // voice helpers for the current opponent.
                if (onlineSessionActive() && friends[current->cursor].user.id == peerUser.id &&
                    (friends[current->cursor].user.flags & 3) == (peerUser.flags & 3)) {
                    recentVoiceLabel(current->cursor, buffer);
                    drawColoredText(314, 82, buffer, 7, 0x80326480);
                } else {
                    friendVoiceLabel(current->cursor, buffer);
                    drawColoredText(314, 82, buffer, 7, 0x80326480);
                }
            }
            for (person = current->firstRow, screenRow = 0;
                 person < friendCount && person < current->firstRow + 3;
                 ++person, ++screenRow) {
                if (current->cursor == person)
                    drawColoredText(198, 124 + screenRow * 18, friends[person].name, 7, 0x80326480);
                else
                    drawColoredText(198, 124 + screenRow * 18, friends[person].name, 7, 0x40326480);
                int icon = friendIcon(person);
                if (icon != NoPlayerIcon) {
                    LIST_ICON(FirstPlayerIcon + icon, 368, (244 + screenRow * 36) / 2);
                }
                if (onlineSessionActive() && friends[person].user.id == peerUser.id &&
                    (friends[person].user.flags & 3) == (peerUser.flags & 3))
                    icon = recentVoiceIcon(person);
                else
                    icon = friendVoiceIcon(person);
                if (icon != NoPlayerIcon) {
                    LIST_ICON(FirstPlayerIcon + icon, 414, (244 + screenRow * 36) / 2);
                }
            }
            if (current->firstRow <= 0) {
                LIST_ICON(ListUp, 198, 112);
                label->rgba = 0x40808080;
            } else {
                LIST_ICON(ListUp, 198, 112);
            }
            if (current->firstRow + 3 >= friendCount) {
                LIST_ICON(ListDown, 198, 172);
                label->rgba = 0x40808080;
            } else {
                LIST_ICON(ListDown, 198, 172);
            }
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[17]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[18]);
        }
        if (buttons & Up) {
            if (friendCount > 0u) {
                --current->cursor;
                if (current->cursor < 0)
                    current->cursor = 0;
                if (current->cursor == current->firstRow) {
                    --current->firstRow;
                    if (current->firstRow < 0)
                        current->firstRow = 0;
                }
            }
        } else if (buttons & Down) {
            if (friendCount > 0u) {
                ++current->cursor;
                if (current->cursor >= friendCount)
                    current->cursor = friendCount - 1;
                if (current->cursor == current->firstRow + 2) {
                    ++current->firstRow;
                    if (current->firstRow + 3 > friendCount)
                        current->firstRow = friendCount - 3;
                }
            }
        }
        if (controls & ButtonB) {
            *current->result = 10;
            current->phase = 1000;
            break;
        }
        if ((controls & ButtonA) && friendCount > 0u) {
            current->answer = 0;
            openFriendActions(&current->answer, current->cursor);
            ++current->phase;
        }
        break;
    case 11:
        drawLobbyDialog(2);
        if (current->answer == 10)
            current->phase = 10;
        else if (current->answer == 15) {
            ++current->phase;
            current->count = 0;
            *current->result = 15;
        }
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
        return;
    }

#include "submit_player_list.inl"
}

RecentList *openRecentList(int *result)
{
    RecentList *task = (RecentList *)createTask(updateRecentList, 30003,
                                               sizeof(RecentList), "LMain");
    task->result = result;
    task->phase = 0;
    return task;
}

// Both forms are present in the retail code. Scrolling is enabled even
// in an active session, where both arrow icons are dimmed.
enum { ShowSinglePeer = 0 };

void updateRecentList(void *data)
{
    char buffer[128];
    int screenRow;
    int unused;
    unsigned controls;
    SpritePacket *label;
    int person;
    unsigned buttons;
    RecentList *current = (RecentList *)data;
    unused = 0;

    if (!menuRepeatBlocked)
        current->phase = 1000;
    buttons = localMenuButtons;
    controls = localPressedButtons;
    switch (current->phase) {
    case 0:
        openLobbyDialog(2, 2);
        current->cursor = 0;
        ++current->phase;
        break;
    case 1:
        current->phase = 10;
        break;
    case 10:
        if (drawLobbyDialog(2)) {
            if (onlineSessionActive())
                buildSprite(&current->heading, &friendMenuArt[PeerHeading]);
            else
                buildSprite(&current->heading, &friendMenuArt[RecentHeading]);
            buildSprite(&current->sprites[current->count++], &friendMenuArt[PlayerDetailsTitle]);
            buildSprite(&current->sprites[current->count++], &friendMenuArt[PlayerStatusTitle]);
            if (recentCount > 0u) {
                drawColoredPixelText(314, 64, recentPlayers[recentCount - 1 - current->cursor].name,
                                     7, 0x80326480);
                buffer[0] = 0;
                recentLabel(recentCount - 1 - current->cursor, buffer);
                drawColoredText(314, 73, buffer, 7, 0x80326480);
                recentVoiceLabel(recentCount - 1 - current->cursor, buffer);
                drawColoredText(314, 82, buffer, 7, 0x80326480);
            }
            if (ShowSinglePeer) {
                drawColoredText(198, 124, recentPlayers[recentCount - 1].name, 7, 0x80326480);
                int icon = recentIcon(recentCount - 1);
                if (icon != NoPlayerIcon) {
                    LIST_ICON(FirstPlayerIcon + icon, 368, 122);
                }
                icon = recentVoiceIcon(recentCount - 1);
                if (icon != NoPlayerIcon) {
                    LIST_ICON(FirstPlayerIcon + icon, 414, 122);
                    if (voiceService.isAudible(peerUser, onlinePort))
                        label->rgba = 0x804f4f80;
                }
            } else {
                for (person = current->firstRow, screenRow = 0;
                     person < recentCount && person < current->firstRow + 3;
                     ++person, ++screenRow) {
                    if (current->cursor == person)
                        drawColoredText(198, 124 + screenRow * 18,
                                        recentPlayers[recentCount - 1 - person].name, 7, 0x80326480);
                    else
                        drawColoredText(198, 124 + screenRow * 18,
                                        recentPlayers[recentCount - 1 - person].name, 7, 0x40326480);
                    int icon = recentIcon(recentCount - 1 - person);
                    if (icon != NoPlayerIcon) {
                        LIST_ICON(FirstPlayerIcon + icon, 368, (244 + screenRow * 36) / 2);
                    }
                    icon = recentVoiceIcon(recentCount - 1 - person);
                    if (icon != NoPlayerIcon) {
                        LIST_ICON(FirstPlayerIcon + icon, 414, (244 + screenRow * 36) / 2);
                        if (voiceService.isAudible(peerUser, onlinePort))
                            label->rgba = 0x804f4f80;
                    }
                }
            }
            if (onlineSessionActive() || current->firstRow <= 0) {
                LIST_ICON(ListUp, 198, 112);
                label->rgba = 0x40808080;
            } else {
                LIST_ICON(ListUp, 198, 112);
            }
            if (onlineSessionActive() || current->firstRow + 3 >= recentCount) {
                LIST_ICON(ListDown, 198, 172);
                label->rgba = 0x40808080;
            } else {
                LIST_ICON(ListDown, 198, 172);
            }
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[17]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[18]);
        }
        if (!ShowSinglePeer) {
            if (buttons & Up) {
                --current->cursor;
                if (current->cursor < 0)
                    current->cursor = 0;
                if (current->cursor == current->firstRow) {
                    --current->firstRow;
                    if (current->firstRow < 0)
                        current->firstRow = 0;
                }
            } else if (buttons & Down) {
                ++current->cursor;
                if (current->cursor >= recentCount)
                    current->cursor = recentCount - 1;
                if (current->cursor == current->firstRow + 2) {
                    ++current->firstRow;
                    if (current->firstRow + 3 > recentCount)
                        current->firstRow = recentCount - 3;
                }
            }
        }
        if (controls & ButtonB) {
            *current->result = 10;
            current->phase = 1000;
            break;
        }
        if ((controls & ButtonA) && recentCount > 0u) {
            current->answer = 0;
            openRecentActions(&current->answer, recentCount - 1 - current->cursor);
            ++current->phase;
        }
        break;
    case 11:
        drawLobbyDialog(2);
        if (current->answer == 10)
            current->phase = 10;
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
        return;
    }

#include "submit_player_list.inl"
}

#undef LIST_ICON
