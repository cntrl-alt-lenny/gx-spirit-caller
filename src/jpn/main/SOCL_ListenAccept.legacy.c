typedef struct {
    char           _0[0x10];
    unsigned short port;
    char           _12[0x2];
    int            a;
    int            b;
} req_0206c52c_t;

extern int SOCL_SocketIsInvalid(int a0);
extern req_0206c52c_t *SOCLi_CreateCommandPacket(void *callback, char *socket, int wait);
extern int SOCLi_ListenAcceptCallBack(void *a);
extern int SOCLi_ExecCommandPacketInRecvPipe(int *p, void *packet);

int SOCL_ListenAccept(char *socket, int a, int b) {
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
    signed char st = *(signed char *)(socket + 0x73);
    int flag2 = 1;
    if (st != 0) {
        if (st != 4) {
            flag2 = 0;
        }
    }
    if (!flag2) {
        return -0x1c;
    }
    signed char mode = *(signed char *)(socket + 0x72);
    if (mode != 1) {
        return -0x6;
    }
    if (*(unsigned short *)(socket + 0x74) == 0) {
        return -0x1c;
    }
    req_0206c52c_t *r = SOCLi_CreateCommandPacket((void *)SOCLi_ListenAcceptCallBack, socket, mode);
    r->port = *(unsigned short *)(socket + 0x74);
    r->a = a;
    r->b = b;
    *(short *)(socket + 0x70) |= 0x2;
    return SOCLi_ExecCommandPacketInRecvPipe((int *)socket, r);
}
