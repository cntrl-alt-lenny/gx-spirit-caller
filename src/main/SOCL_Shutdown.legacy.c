typedef struct {
    char          _0[0x68];
    char         *owner;
    char          _6c[0x4];
    volatile short flags;
    signed char    mode;
} sock_0206dad8_t;

extern int SOCL_SocketIsInvalid(int a0);
extern void *SOCLi_CreateCommandPacket(void *a0, char *a1, int a2);
extern int SOCLi_ShutdownCallBack(void *p);
extern int SOCLi_ExecCommandPacketInSendPipe(int *p, void *req);

int SOCL_Shutdown(sock_0206dad8_t *s) {
    char *o;
    void *r;

    if (SOCL_SocketIsInvalid((int)s) != 0) {
        return -0x1c;
    }
    int flag = 0;
    if (s != 0) {
        flag = (s->flags & 0x1) != 0;
    }
    if (!flag) {
        return -0x27;
    }
    if (!(s->flags & 0x4) || (s->flags & 0x8)) {
        return -0x38;
    }
    s->flags |= 0x8;
    o = s->owner;
    if (o != 0 && *(char **)(o + 0x10c) != 0) {
        r = SOCLi_CreateCommandPacket((void *)SOCLi_ShutdownCallBack, *(char **)(o + 0x10c), s->mode);
        if (r == 0) {
            return -0x21;
        }
        return SOCLi_ExecCommandPacketInSendPipe(*(int **)(o + 0x10c), r);
    }
    return 0;
}
