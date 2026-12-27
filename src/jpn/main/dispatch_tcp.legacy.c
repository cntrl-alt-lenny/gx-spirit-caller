typedef struct {
    unsigned char pad[12];
    unsigned short half_c;
    unsigned short half_e;
} A0_02072544_t;

extern int check_tcpudpsum(void *packet, unsigned int a1, char *header, unsigned int initial);
extern void dt_syn(unsigned short *header, unsigned short *packet, int size);
extern void dt_synack(A0_02072544_t *header, unsigned short *packet, void *arg);
extern void dt_ack(unsigned short *header, unsigned short *packet, int size);
extern void dt_fin(int header, int packet, int size);
extern void dt_rst(int a, int b);
extern void tcp_send_rst(unsigned short *header, unsigned short *packet, unsigned int base,
    int arg);

void dispatch_tcp(unsigned short *header, unsigned short *packet, int size) {
    int flags;

    if (check_tcpudpsum(packet, size, (char *)header, 6)) {
        return;
    }
    size -= (((unsigned char *)packet)[12] & 0xf0) / 4;
    flags = ((unsigned char *)packet)[13];
    switch (flags & 0x17) {
    case 2:
        if (flags & 0x28) {
            return;
        }
        dt_syn(header, packet, size);
        return;
    case 0x12:
        if (flags & 0x28) {
            return;
        }
        dt_synack((A0_02072544_t *)header, packet, (void *)size);
        return;
    case 0x10:
    case 0x11:
        dt_ack(header, packet, size);
        return;
    case 1:
        dt_fin((int)header, (int)packet, size);
        return;
    default:
        if (flags & 4) {
            dt_rst((int)header, (int)packet);
            return;
        }
        tcp_send_rst(header, packet, size, 0);
        return;
    }
}
