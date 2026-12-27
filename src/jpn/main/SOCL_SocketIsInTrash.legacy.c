extern int SOCLi_SocketGetNextPtr(int self, int target);
extern char data_0219ec6c[];

int SOCL_SocketIsInTrash(int socket) {
    return SOCLi_SocketGetNextPtr((int)data_0219ec6c, socket) != 0;
}
