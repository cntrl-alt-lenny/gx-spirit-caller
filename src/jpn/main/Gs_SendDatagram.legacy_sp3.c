/* Gs_SendDatagram: sendto wrapper. Copies the caller's socket address, stamps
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
extern int Gs_CheckSocketResult(int result, int fallback);
extern int SOC_SendTo(int sock, const void *buf, int len, int flags, SockAddr *to);

int Gs_SendDatagram(int sock, const void *buf, int len, int flags, const SockAddr *to, int tolen) {
    SockAddr remote;

    __memcpy(&remote, to, sizeof(SockAddr));
    remote.len = tolen;
    return Gs_CheckSocketResult(SOC_SendTo(sock, buf, len, flags, &remote), -1);
}
