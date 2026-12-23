/* SOCL_SocketIsInTrash: StyleA -> helper(g, a0) != 0. */
extern int SOCLi_SocketGetNextPtr(int g, int a0);
extern char data_0219ec6c[];
int SOCL_SocketIsInTrash(int a0) {
    return SOCLi_SocketGetNextPtr((int)data_0219ec6c, a0) != 0;
}
