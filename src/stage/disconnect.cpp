#include "lobby_display.h"
#include "lobby_results.h"
#include "voice_chat.h"
#include "draw_queue.h"
#include "input.h"
#include "linkage.h"
#include "packet_api.h"
#include "save_task.h"

extern "C" int __stdcall Present(void *, void *, void *, void *);

DATA_SECTION int sessionClosing = 0;
DATA_SECTION int holdFade = 0;

DisconnectTask *openDisconnectNotice(int *result)
{
    DisconnectTask *task = (DisconnectTask *)createTask(updateDisconnectNotice, 30010,
                                                        sizeof(DisconnectTask), "LMain");
    task->phase = 0;
    task->result = result;
    task->linkLost = !onlineSessionActive() && !linkActive();
    holdFade = 1;
    sessionClosing = 1;
    menuRepeatBlocked = 0;
    return task;
}

void updateDisconnectNotice(void *data)
{
    DisconnectTask *notice = (DisconnectTask *)data;
    SpritePacket *packet;
    switch (notice->phase) {
    case 0:
        ++notice->phase;
        break;
    case 1:
        openLobbyDialog(0, 0);
        notice->count = 0;
        while (1) {
            pollLinkStatus();
            if (!linkActive())
                notice->linkLost = 1;
            pollControllerPorts(controllerPorts);
            if (drawLobbyDialog(0)) {
                if (notice->linkLost) {
                    buildSprite(&notice->sprites[notice->count++], &lobbyDialogLayouts[LostLinkPanel]);
                } else if (isSessionHost()) {
                    buildSprite(&notice->sprites[notice->count++], &lobbyDialogLayouts[HostDisconnectPanel]);
                    buildSprite(&notice->sprites[notice->count++], &lobbyPrompts[1]);
                } else {
                    buildSprite(&notice->sprites[notice->count++], &lobbyDialogLayouts[GuestDisconnectPanel]);
                }
            }
            if ((int)controllerPorts[onlinePort].analogPrevious[1] > 0 && notice->linkLost) {
                if (provisionalLoss)
                    undoProvisionalLoss();
                beginLobbyUpdate(0);
                *notice->result = 10;
                destroyTask(notice);
                return;
            }
            if ((int)controllerPorts[onlinePort].analogPrevious[0] > 0) {
                if (notice->linkLost) {
                    launchDashboard(6);
                } else {
                    if (provisionalLoss)
                        undoProvisionalLoss();
                    beginLobbyUpdate(0);
                    *notice->result = 10;
                    destroyTask(notice);
                }
                return;
            }
            for (int i = 0; i < notice->count; ++i) {
                packet = &notice->sprites[i];
                packetCursor = setPacketTexture(packetCursor, packet->texture);
                packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
                packetCursor = submitSprite(packetCursor, packet);
            }
            notice->count = 0;
            drawQueue.flush();
            Present(0, 0, 0, 0);
        }
        break;
    }
}
