typedef struct {
    unsigned char b[8];
} SockAddr;

extern int func_0206ee40(int s, void *sa);
extern int func_02054ea8(int a, int b);

int func_02054db8(int sock, SockAddr *addr, unsigned char len) {
    SockAddr tmp;

    tmp = *addr;
    tmp.b[0] = len;
    return func_02054ea8(func_0206ee40(sock, &tmp), -1);
}
