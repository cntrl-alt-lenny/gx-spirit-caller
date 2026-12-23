typedef struct {
    unsigned char b[8];
} SockAddr;

extern int func_0206edcc(int s, void *sa);
extern int func_02054e34(int a, int b);

int func_02054d44(int sock, SockAddr *addr, unsigned char len) {
    SockAddr tmp;

    tmp = *addr;
    tmp.b[0] = len;
    return func_02054e34(func_0206edcc(sock, &tmp), -1);
}
