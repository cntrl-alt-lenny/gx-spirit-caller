extern int SOCL_SocketIsInvalid(int a0);
extern int SOCLi_ExecBindCommand(char *self);

int SOCL_Bind(char *socket, unsigned short port) {
    if (SOCL_SocketIsInvalid((int)socket) != 0) {
        return -0x1c;
    }
    int flag = 0;
    if (socket != 0) {
        flag = (*(short *)(socket + 0x70) & 0x1) != 0;
    }
    if (!flag) {
        return -0x27;
    }
    if (*(short *)(socket + 0x70) & 0x2) {
        return -0x7;
    }
    *(unsigned short *)(socket + 0x74) = port;
    if (*(signed char *)(socket + 0x73) != 1) {
        return 0;
    }
    return SOCLi_ExecBindCommand(socket);
}
