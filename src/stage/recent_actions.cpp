#include "friend_menu.h"
#include "debug_text.h"
#include "input.h"
#include "packet_api.h"

RecentActions *openRecentActions(int *result, int index)
{
    RecentActions *task = (RecentActions *)createTask(updateRecentActions, 30004,
                                                     sizeof(RecentActions), "LMain");
    task->result = result;
    task->phase = 0;
    task->player = index;
    task->user = recentPlayers[task->player].user;
    return task;
}

void updateRecentActions(void *data)
{
    RecentActions *current = (RecentActions *)data;
    unsigned buttons, controls;
    SpritePacket *label;
    if (!menuRepeatBlocked)
        current->phase = 1000;
    buttons = localMenuButtons;
    controls = localPressedButtons;
    // The recent list only checks that the original user is still present.
    // It keeps the saved row even when the user moved.
    int match;
    for (match = 0; match < recentCount; ++match) {
        if (recentPlayers[match].user.id == current->user.id &&
            (recentPlayers[match].user.flags & 3) == (current->user.flags & 3))
            break;
    }
    if (match >= recentCount)
        current->phase = 1000;

    switch (current->phase) {
    case 0:
        current->cursor = 0;
        ++current->phase;
        break;
    case 1:
        openLobbyDialog(3, 3);
        current->muted = onlineTasks.isMuted(onlinePort, recentPlayers[current->player].user);
        if (current->muted)
            current->muteChoice = 1;
        else
            current->muteChoice = 0;
        current->phase = 10;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        if (drawLobbyDialog(3)) {
            buildSprite(&current->heading, &friendMenuArt[RecentActionsHeading]);
            drawColoredPixelText(160, 91, recentPlayers[current->player].name, 7, 0x80326480);
            current->actionCount = 0;
            int index = recentFriendIndex(current->player);
            if (index == -1) {
                current->actions[current->actionCount++] = SendFriendRequest;
                current->actions[current->actionCount++] = PlayerFeedback;
                current->actions[current->actionCount++] = EditMute;
            } else {
                buildSprite(&current->heading, &friendMenuArt[RecentFriendHeading]);
                if (friends[index].state & RequestReceived) {
                    current->actions[current->actionCount++] = AcceptFriendRequest;
                    current->actions[current->actionCount++] = DeclineFriendRequest;
                    current->actions[current->actionCount++] = BlockFriendRequest;
                    current->actions[current->actionCount++] = RequestFeedback;
                    current->actions[current->actionCount++] = EditMute;
                } else if (friends[index].state & RequestSent) {
                    current->actions[current->actionCount++] = PlayerFeedback;
                    current->actions[current->actionCount++] = CancelFriendRequest;
                    current->actions[current->actionCount++] = EditMute;
                } else {
                    current->actions[current->actionCount++] = PlayerFeedback;
                    current->actions[current->actionCount++] = EditMute;
                }
            }

            for (int i = 0; i < current->actionCount; ++i) {
                label = &current->sprites[current->count++];
                buildSprite(label, &friendMenuArt[FirstAction + current->actions[i]]);
                label->corners[0].y += ((212 + i * 18) / 2) << 4;
                label->corners[1].y += ((212 + i * 18) / 2) << 4;
                if (current->cursor == i)
                    label->rgba = 0x80808080;
                if (current->actions[i] == EditMute) {
                    label = &current->sprites[current->count++];
                    buildSprite(label, &friendMenuArt[FirstMuteChoice + current->muteChoice]);
                    label->corners[0].x += 386 << 4;
                    label->corners[1].x += 386 << 4;
                    label->corners[0].y += ((212 + i * 18) / 2) << 4;
                    label->corners[1].y += ((212 + i * 18) / 2) << 4;
                    if (current->phase == 11)
                        label->rgba = 0x80808080;
                    else
                        label->rgba = 0x40808080;
                    if (current->phase == 11) {
                        label = &current->sprites[current->count++];
                        buildSprite(label, &lobbyDialogLayouts[28]);
                        label->corners[0].x += 362 << 4;
                        label->corners[1].x += 362 << 4;
                        label->corners[0].y += ((212 + i * 18) / 2) << 4;
                        label->corners[1].y += ((212 + i * 18) / 2) << 4;
                        label = &current->sprites[current->count++];
                        buildSprite(label, &lobbyDialogLayouts[29]);
                        label->corners[0].x += 478 << 4;
                        label->corners[1].x += 478 << 4;
                        label->corners[0].y += ((212 + i * 18) / 2) << 4;
                        label->corners[1].y += ((212 + i * 18) / 2) << 4;
                    }
                }
            }
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[19]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[20]);
        }

        if (current->phase == 12) {
            if (current->answer == 10)
                current->phase = 10;
            break;
        }
        // The confirmation uses the matching friend row. Both operations
        // below use the original recent-player row on return.
        if (current->phase == 14) {
            if (current->answer == 1)
                current->phase = 10;
            if (current->answer == 2) {
                removeFriend(current->player);
                *current->result = 10;
                current->phase = 1000;
            }
            break;
        }
        if (current->phase == 13) {
            if (current->answer == 1)
                current->phase = 10;
            if (current->answer == 2) {
                blockFriend(current->player);
                *current->result = 10;
                current->phase = 1000;
            }
            break;
        }

#include "action_cursor.inl"

        if (controls & ButtonA) {
            if (current->phase == 11) {
                if (!current->muteChoice) {
                    if (current->muted) {
                        onlineTasks.unmute(onlinePort, recentPlayers[current->player].user);
                        current->muted = 0;
                        if (onlineSessionActive() && recentPlayers[current->player].user.id == peerUser.id &&
                            (recentPlayers[current->player].user.flags & 3) == (peerUser.flags & 3)) {
                            if (voiceState() > VoiceRestricted)
                                voiceService.setMuted(peerUser, onlinePort, 0);
                            updateVoiceChat();
                        }
                    }
                } else {
                    if (!current->muted) {
                        onlineTasks.mute(onlinePort, recentPlayers[current->player].user);
                        current->muted = 1;
                        if (onlineSessionActive() && recentPlayers[current->player].user.id == peerUser.id &&
                            (recentPlayers[current->player].user.flags & 3) == (peerUser.flags & 3)) {
                            if (voiceState() > VoiceRestricted)
                                voiceService.setMuted(peerUser, onlinePort, 1);
                            updateVoiceChat();
                        }
                    }
                }
                --current->phase;
            } else if (current->phase == 10) {
                switch (current->actions[current->cursor]) {
                case SendFriendRequest:
                    requestFriend(current->player);
                    *current->result = 10;
                    current->phase = 1000;
                    break;
                case DeleteFriend:
                    current->answer = 0;
                    confirmRemoveFriend(&current->answer, recentFriendIndex(current->player));
                    current->phase = 14;
                    break;
                case AcceptFriendRequest:
                    acceptFriend(recentFriendIndex(current->player));
                    *current->result = 10;
                    current->phase = 1000;
                    break;
                case DeclineFriendRequest:
                    declineFriend(recentFriendIndex(current->player));
                    *current->result = 10;
                    current->phase = 1000;
                    break;
                case BlockFriendRequest:
                    current->answer = 0;
                    confirmBlockFriend(&current->answer, recentFriendIndex(current->player));
                    current->phase = 13;
                    break;
                case CancelFriendRequest:
                    current->answer = 0;
                    removeFriend(recentFriendIndex(current->player));
                    *current->result = 10;
                    current->phase = 1000;
                    break;
                case PlayerFeedback:
                case RequestFeedback:
                    current->answer = 0;
                    openFeedback(&current->answer, current->player);
                    current->phase = 12;
                    break;
                case EditMute:
                    ++current->phase;
                }
            }
        }
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
        return;
    }

    packetCursor = setPacketTexture(packetCursor, current->heading.texture);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = submitSprite(packetCursor, &current->heading);
#include "submit_lobby_sprites.inl"
}
