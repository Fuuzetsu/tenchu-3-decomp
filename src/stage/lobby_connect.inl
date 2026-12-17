// A failed nonblocking connect still enters the handshake polling loop.
memcpy(&joinedSession, &JOIN_TARGET.id, sizeof(joinedSession));
memcpy(&joinedKey, &JOIN_TARGET.key, sizeof(joinedKey));
memcpy(&hostNetworkAddress, &JOIN_TARGET.address, sizeof(hostNetworkAddress));
int status = XNetRegisterKey(&joinedSession, &joinedKey);
if (!status)
    status = XNetXnAddrToInAddr(&hostNetworkAddress, &joinedSession, &hostAddress);
strcpy(guestName, localAccount.name);
SessionEndpoint address;
address.family = 2;
address.address = hostAddress;
address.port = htons(1002);
if (streamSocket.connect(&address))
    WSAGetLastError();
current->pulse = 128;
current->cursor = 0;
current->timer = 0;
current->top = 0;
current->phase = ConnectToHost;
