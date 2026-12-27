typedef struct {
    char _0[0x10];
    int  a;
    int  b;
    unsigned short *port;
    unsigned int *addr;
} req_0206ceb8_t;

extern req_0206ceb8_t *SOCLi_CreateCommandPacket(void *callback, char *socket, int wait);
extern int SOCLi_ReadCallBack(void *a);
extern int SOCLi_ExecCommandPacketInRecvPipe(int *p, void *packet);

int SOCLi_ExecReadCommand(char *socket, int a, int b, unsigned short *port, unsigned int *addr) {
    req_0206ceb8_t *r = SOCLi_CreateCommandPacket((void *)SOCLi_ReadCallBack, socket, 1);

    r->a = a;
    r->b = b;
    r->port = port;
    r->addr = addr;
    return SOCLi_ExecCommandPacketInRecvPipe((int *)socket, r);
}
