/* func_02054c34: sendto wrapper. Copies the caller's socket address, stamps
 * its length byte with tolen, sends, and records a negative result as the
 * last error while returning -1. */

typedef struct {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned int addr;
} SockAddr;

/* mwcc's built-in copy: a small constant size is expanded inline */
extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern int func_02054e34(int a, int b);
extern int func_0206ec58(int sock, const void *buf, int len, int flags, SockAddr *to);

int func_02054c34(int sock, const void *buf, int len, int flags, const SockAddr *to, int tolen) {
    SockAddr remote;

    __memcpy(&remote, to, sizeof(SockAddr));
    remote.len = tolen;
    return func_02054e34(func_0206ec58(sock, buf, len, flags, &remote), -1);
}
