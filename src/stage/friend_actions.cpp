#include "friend_menu.h"
#include "debug_text.h"
#include "input.h"
#include "linkage.h"
#include "packet_api.h"

DATA_SECTION int choosingInvite = 0;
DATA_SECTION int inviteCancelled = 0;
DATA_SECTION int joiningFriend = 0;
DATA_SECTION int byInvitation = 0;

FriendActions *openFriendActions(int *result, int index)
{
    FriendActions *task = (FriendActions *)createTask(updateFriendActions, 30004,
                                                     sizeof(FriendActions), "LMain");
    task->result = result;
    task->phase = 0;
    task->player = index;
    task->user = friends[task->player].user;
    return task;
}

void updateFriendActions(void *data)
{
    FriendActions *current = (FriendActions *)data;
    unsigned buttons, controls;
    SpritePacket *label;
    if (!menuRepeatBlocked) {
        if (current->answer == 11)
            *current->result = current->answer;
        current->phase = 1000;
    }
    buttons = localMenuButtons;
    controls = localPressedButtons;
    int match;
    for (match = 0; match < friendCount; ++match) {
        if (friends[match].user.id == current->user.id &&
            (friends[match].user.flags & 3) == (current->user.flags & 3))
            break;
    }
    if (match >= friendCount)
        current->phase = 1000;
    else
        current->player = match;

    switch (current->phase) {
    case 0:
        current->cursor = 0;
        ++current->phase;
        break;
    case 1:
        openLobbyDialog(3, 3);
        current->muted = onlineTasks.isMuted(onlinePort, friends[current->player].user);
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
        if (drawLobbyDialog(3)) {
            buildSprite(&current->heading, &friendMenuArt[FriendActionsHeading]);
            drawColoredPixelText(160, 91, friends[current->player].name, 7, 0x80326480);
            unsigned state = friends[current->player].state;
            unsigned pending = RequestSent | RequestReceived | InviteReceived;
            current->actionCount = 0;
            if (!(state & pending) && ((state & 0x20000000) || !(state & InviteSent)) &&
                ((isSessionHost() && !onlineSessionActive() && hostingLobby) || choosingInvite))
                current->actions[current->actionCount++] = InviteToGame;
            if ((state & InviteSent) && !(state & 0x10000000) && !(state & 0x20000000))
                current->actions[current->actionCount++] = CancelGameInvite;
            if ((state & InviteReceived) && !joiningInvite) {
                current->actions[current->actionCount++] = AcceptGameInvite;
                current->actions[current->actionCount++] = DeclineGameInvite;
            }
            if (state & RequestSent)
                current->actions[current->actionCount++] = CancelFriendRequest;
            if (state & RequestReceived) {
                current->actions[current->actionCount++] = AcceptFriendRequest;
                current->actions[current->actionCount++] = DeclineFriendRequest;
                current->actions[current->actionCount++] = BlockFriendRequest;
            }
            if ((state & FriendJoinable) && (friends[current->player].state & FriendJoinable))
                current->actions[current->actionCount++] = JoinFriend;
            if (!(state & RequestReceived) && !(state & RequestSent))
                current->actions[current->actionCount++] = DeleteFriend;

            for (int i = 0; i < current->actionCount; ++i) {
                label = &current->sprites[current->count++];
                buildSprite(label, &friendMenuArt[FirstAction + current->actions[i]]);
                label->corners[0].y += ((212 + i * 18) / 2) << 4;
                label->corners[1].y += ((212 + i * 18) / 2) << 4;
                if (current->cursor == i)
                    label->rgba = 0x80808080;
            }
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[19]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[20]);
        }

        if (current->phase == 12) {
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
                        onlineTasks.unmute(onlinePort, friends[current->player].user);
                        if (friends[current->player].user.id == peerUser.id &&
                            (friends[current->player].user.flags & 3) == (peerUser.flags & 3)) {
                            voiceService.setMuted(peerUser, onlinePort, 0);
                            if (onlineSessionActive())
                                updateVoiceChat();
                        }
                        current->muted = 0;
                    }
                } else {
                    if (!current->muted) {
                        onlineTasks.mute(onlinePort, friends[current->player].user);
                        if (friends[current->player].user.id == peerUser.id &&
                            (friends[current->player].user.flags & 3) == (peerUser.flags & 3)) {
                            voiceService.setMuted(peerUser, onlinePort, 1);
                            if (onlineSessionActive())
                                updateVoiceChat();
                        }
                        current->muted = 1;
                    }
                }
                --current->phase;
            } else if (current->phase == 10) {
                switch (current->actions[current->cursor]) {
                case InviteToGame:
                    if (choosingInvite)
                        *current->result = 11;
                    else {
                        inviteFriend(current->player);
                        *current->result = 10;
                    }
                    selectedFriend = current->user;
                    menuRepeatBlocked = 0;
                    current->phase = 1000;
                    break;
                case JoinFriend:
                    joiningFriend = 1;
                    hostingLobby = 1;
                    menuRepeatBlocked = 0;
                    byInvitation = 0;
                    selectedFriend = current->user;
                    acceptedInvite.sender = friends[current->player];
                    *current->result = 10;
                    current->phase = 1000;
                    break;
                case CancelGameInvite:
                    openLobbyDialog(0, 4);
                    current->phase = 20;
                    break;
                case AcceptGameInvite:
                    joiningFriend = 1;
                    hostingLobby = 1;
                    menuRepeatBlocked = 0;
                    byInvitation = 1;
                    selectedFriend = current->user;
                    acceptedInvite.sender = friends[current->player];
                    *current->result = 10;
                    current->phase = 1000;
                    break;
                case DeclineGameInvite:
                    declineGameInvite(current->player);
                    *current->result = 10;
                    current->phase = 1000;
                    break;
                case EditMute:
                    ++current->phase;
                    break;
                case DeleteFriend:
                    current->answer = 0;
                    confirmRemoveFriend(&current->answer, current->player);
                    current->phase = 12;
                    break;
                case AcceptFriendRequest:
                    acceptFriend(current->player);
                    *current->result = 10;
                    current->phase = 1000;
                    break;
                case DeclineFriendRequest:
                    declineFriend(current->player);
                    *current->result = 10;
                    current->phase = 1000;
                    break;
                case BlockFriendRequest:
                    current->answer = 0;
                    confirmBlockFriend(&current->answer, current->player);
                    current->phase = 13;
                    break;
                case CancelFriendRequest:
                    current->answer = 0;
                    removeFriend(current->player);
                    current->phase = 13;
                }
            }
        }
        break;
    case 20:
        if (drawLobbyDialog(4)) {
            buildSprite(&current->sprites[current->count++], &lobbyDialogLayouts[55]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[0]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[9]);
        }
        if (controls & ButtonB) {
            holdFade = 0;
            current->phase = 10;
        } else if (controls & ButtonA) {
            holdFade = 0;
            cancelInvite(current->player);
            inviteCancelled = 1;
            menuRepeatBlocked = 0;
            *current->result = 10;
            current->phase = 1000;
        }
        break;
    case 21:
        drawLobbyDialog(3);
        if (current->timer++ > 30) {
            menuRepeatBlocked = 0;
            *current->result = 10;
            current->phase = 1000;
        }
        break;
    case 30:
        // The empty check preserves VC7.1 register allocation at close.
        if (current->answer) {}
        drawLobbyDialog(3);
        drawLobbyDialog(4);
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
        return;
    }

    if (current->phase < 20) {
        packetCursor = setPacketTexture(packetCursor, current->heading.texture);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitSprite(packetCursor, &current->heading);
    }
#include "submit_lobby_sprites.inl"
}
