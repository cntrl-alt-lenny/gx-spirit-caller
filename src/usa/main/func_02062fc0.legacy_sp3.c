struct Sock { int handle; };
struct Addr { unsigned short fam; unsigned short port; unsigned int ip; };

extern int Gs_IsSocketReadable(int a0);
extern int func_02054ca0(int a, void *b, int c, int d, struct Addr *e, int *f);
extern int Gs_GetSocketError(int a);
extern int func_02063114(struct Sock *s, unsigned int ip, unsigned int port);
extern int Gt2_DispatchDatagram(struct Sock *self, void *data, int len, unsigned int ip,
        unsigned int port);
extern void func_02064450(struct Sock *s);

#define SWAP16(x) ((unsigned short)((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00)))

int func_02062fc0(struct Sock *s) {
    unsigned char buf[0x5dc];
    struct Addr addr;
    int addrlen;
    int n;
    int err;

    while (Gs_IsSocketReadable(s->handle)) {
        addrlen = 8;
        n = func_02054ca0(s->handle, buf, 0x5dc, 0, &addr, &addrlen);
        if (n == -1) {
            err = Gs_GetSocketError(s->handle);
            if (err == -15) {
                if (!func_02063114(s, addr.ip, SWAP16(addr.port))) {
                    return 0;
                }
            } else if (err != -35) {
                func_02064450(s);
                return 0;
            }
        } else {
            if (!Gt2_DispatchDatagram(s, buf, n, addr.ip, SWAP16(addr.port))) {
                return 0;
            }
        }
    }
    return 1;
}
