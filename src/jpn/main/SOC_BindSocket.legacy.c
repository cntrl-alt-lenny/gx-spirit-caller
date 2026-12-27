/* SOC_BindSocket: byte-swap halfword + tail-call. */

extern int SOCL_Bind(int socket, unsigned int port);

int SOC_BindSocket(int p, void *src) {
    int h = *(unsigned short *)((char *)src + 2);
    return SOCL_Bind(p,
        (unsigned int)(unsigned short)(((h >> 8) & 0xff) | ((h << 8) & 0xff00)));
}
