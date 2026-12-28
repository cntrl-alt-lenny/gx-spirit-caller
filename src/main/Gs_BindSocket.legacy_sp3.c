typedef struct {
    unsigned char b[8];
} SockAddr;

struct SocketAddress;
extern int SOC_BindSocket(int socket, struct SocketAddress *address);
extern int Gs_CheckSocketResult(int result, int fallback);

int Gs_BindSocket(int sock, SockAddr *addr, unsigned char len) {
    SockAddr tmp;

    if (*(unsigned short *)&addr->b[2] == 0) {
        return 0;
    }
    tmp = *addr;
    tmp.b[0] = len;
    /* SockAddr is a SocketAddress in bytes: the bytes of the game copy it byte by byte. */
    return Gs_CheckSocketResult(SOC_BindSocket(sock, (struct SocketAddress *)&tmp), -1);
}
