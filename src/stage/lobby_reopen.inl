#include "lobby_slots.inl"
hostingLobby = 1;
joinCancelled = 0;
guestAccepted = 0;
unsigned flags = presenceFlags();
if (signedIn)
    XOnlineNotificationSetState(onlinePort, flags, hostedMatch.id, 0, 0);
