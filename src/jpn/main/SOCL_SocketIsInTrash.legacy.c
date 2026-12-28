extern int SOCLi_SocketGetNextPtr(int self, int target);
extern char gSoclTrashSockets[];

int SOCL_SocketIsInTrash(int socket) {
    return SOCLi_SocketGetNextPtr((int)gSoclTrashSockets, socket) != 0;
}
