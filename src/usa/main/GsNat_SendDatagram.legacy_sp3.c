typedef struct {
    unsigned char  len;
    unsigned char  family;
    unsigned short port;
    unsigned int   addr;
} sockaddr_02065dc0_t;

extern int Gs_SendDatagram(int sock, void *buf, int len, int flags, sockaddr_02065dc0_t *to, int tolen);

int GsNat_SendDatagram(int sock, unsigned int addr, int port, void *buf, int len) {
    sockaddr_02065dc0_t sa;

    sa.addr = addr;
    sa.family = 2;
    sa.port = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
    return Gs_SendDatagram(sock, buf, len, 0, &sa, 8);
}
