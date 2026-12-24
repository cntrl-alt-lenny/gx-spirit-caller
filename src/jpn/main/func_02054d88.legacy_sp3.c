typedef struct {
    unsigned char b[8];
} SockAddr;

extern int func_0206ee2c(int p, void *src);
extern int Gs_CheckSocketResult(int a, int b);

int func_02054d88(int sock, SockAddr *addr, unsigned char len) {
    SockAddr tmp;

    if (*(unsigned short *)&addr->b[2] == 0) {
        return 0;
    }
    tmp = *addr;
    tmp.b[0] = len;
    return Gs_CheckSocketResult(func_0206ee2c(sock, &tmp), -1);
}
