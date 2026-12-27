typedef struct {
    unsigned char b[8];
} SockAddr;

extern int SOC_BindSocket(int p, void *src);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054dfc(int sock, SockAddr *addr, unsigned char len) {
    SockAddr tmp;

    if (*(unsigned short *)&addr->b[2] == 0) {
        return 0;
    }
    tmp = *addr;
    tmp.b[0] = len;
    return Gs_CheckSocketResult(SOC_BindSocket(sock, &tmp), -1);
}
