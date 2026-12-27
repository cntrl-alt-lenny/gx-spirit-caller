typedef struct {
    unsigned char b[8];
} SockAddr;

extern int SOC_Connect(int s, void *sa);
extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054d44(int sock, SockAddr *addr, unsigned char len) {
    SockAddr tmp;

    tmp = *addr;
    tmp.b[0] = len;
    return Gs_CheckSocketResult(SOC_Connect(sock, &tmp), -1);
}
