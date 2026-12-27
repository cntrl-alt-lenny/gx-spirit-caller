extern int SOCL_SocketIsInvalid(int a0);

int SOCL_Listen(char *socket) {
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
        return -0x1c;
    }

    signed char b = *(signed char *)(socket + 0x73);
    int flag2 = 1;
    if (b != 0) {
        if (b != 4) {
            flag2 = 0;
        }
    }
    if (!flag2) {
        return -0x1c;
    }

    if (*(signed char *)(socket + 0x72) == 1) {
        return 0;
    }
    return -0x6;
}
