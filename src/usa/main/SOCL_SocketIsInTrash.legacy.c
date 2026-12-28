struct Socket;
extern struct Socket **SOCLi_SocketGetNextPtr(struct Socket **head, struct Socket *socket);
extern struct Socket *gSoclTrashSockets;

int SOCL_SocketIsInTrash(int socket) {
    return SOCLi_SocketGetNextPtr(&gSoclTrashSockets, (struct Socket *)socket) != 0;
}
