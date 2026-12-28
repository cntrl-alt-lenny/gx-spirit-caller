typedef struct {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned int addr;
} sockaddr_0206ee40_t;

struct Socket;
extern int SOCL_Connect(struct Socket *socket, unsigned short port, unsigned int address);

int SOC_Connect(void *s, sockaddr_0206ee40_t *sa) {
    unsigned int a = sa->addr;

    return SOCL_Connect(s, ((sa->port >> 8) & 0xff) | ((sa->port << 8) & 0xff00), ((a >> 24) &
        0xff) | ((a >> 8) & 0xff00) | ((a << 8) & 0xff0000) | ((a << 24) & 0xff000000));
}
