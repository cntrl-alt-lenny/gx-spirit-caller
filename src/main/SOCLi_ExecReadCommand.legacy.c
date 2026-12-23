typedef struct {
    char _0[0x10];
    int  a;
    int  b;
    unsigned short *port;
    unsigned int *addr;
} req_0206ceb8_t;

extern req_0206ceb8_t *SOCLi_CreateCommandPacket(void *a0, char *a1, int a2);
extern int SOCLi_ReadCallBack(void *a);
extern int SOCLi_ExecCommandPacketInRecvPipe(int *p, void *req);

int SOCLi_ExecReadCommand(char *s, int a, int b, unsigned short *port, unsigned int *addr) {
    req_0206ceb8_t *r = SOCLi_CreateCommandPacket((void *)SOCLi_ReadCallBack, s, 1);

    r->a = a;
    r->b = b;
    r->port = port;
    r->addr = addr;
    return SOCLi_ExecCommandPacketInRecvPipe((int *)s, r);
}
