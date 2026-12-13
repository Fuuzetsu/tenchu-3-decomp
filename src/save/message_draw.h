#include "packet_api.h"
#include "save_task.h"

#define DRAW_MESSAGE(packet, layout)                             \
    buildSprite(&(packet), &(layout));                           \
    setPacketTexture(0, (layout).texture);                       \
    submitSprite(packetCursor, &(packet))

// The warning dialog moves the same artwork right by 16 pixels
// and up by half its height.
#define DRAW_WARNING(packet, layout)                             \
    buildSprite(&(packet), &(layout));                           \
    (packet).corners[0].x += 16 << 4;                            \
    (packet).corners[1].x += 16 << 4;                            \
    (packet).corners[0].y -= height << 3;                        \
    (packet).corners[1].y -= height << 3;                        \
    setPacketTexture(0, (layout).texture);                       \
    submitSprite(packetCursor, &(packet))

#define SHOW_BUTTONS(id)                                         \
    ((id) == ConfirmLoad || (id) == ConfirmSave || (id) == SaveChoice || \
     (id) == ConfirmExit || (id) == ConfirmOverwrite || (id) == ConfirmNewSave)
