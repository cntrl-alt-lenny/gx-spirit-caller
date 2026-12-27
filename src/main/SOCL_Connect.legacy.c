extern int SOCL_SocketIsInvalid(int param0);
extern int SOCLi_ExecBindCommand(char *self);
extern int data_02101e48;

int SOCL_Connect(char *socket, int port, int address) {
    int flag;
    signed char b;
    int flag2;
    int result;

    if (SOCL_SocketIsInvalid((int)socket) != 0 || (*(volatile short *)(socket + 0x70) & 8)) {
        return -28;
    }
    flag = 0;
    if (socket != 0) {
        flag = (*(volatile short *)(socket + 0x70) & 1) != 0;
    }
    if (!flag) {
        return -39;
    }
    b = *(signed char *)(socket + 0x73);
    flag2 = 1;
    if (b != 0) {
        if (b != 4) {
            flag2 = 0;
        }
    }
    if (flag2) {
        if (*(volatile short *)(socket + 0x70) & 4) {
            return *(signed char *)(socket + 0x72) == 1 ? -30 : 0;
        }
        if (*(volatile short *)(socket + 0x70) & 2) {
            if (*(volatile short *)(socket + 0x70) & 0x40) {
                return *(int *)(socket + 0x6c);
            }
            return data_02101e48;
        }
        *(short *)(socket + 0x76) = port;
        *(int *)(socket + 0x78) = address;
        result = SOCLi_ExecBindCommand(socket);
        if (*(signed char *)(socket + 0x72) != 1) {
            result = -26;
        }
        return result;
    }
    *(short *)(socket + 0x76) = port;
    *(int *)(socket + 0x78) = address;
    return 0;
}
