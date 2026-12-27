/* find_specific_socket: find the connection for (a0, a1) and dispatch on its state. */
typedef struct {
    unsigned char _pad_00[8];
    unsigned char f8;
    unsigned char _pad_09[0x28 - 9];
    int f28;
} Conn;

extern Conn *find_socket(void *header, void *packet);
extern void dt_syn_LISTEN(void *header, void *packet, Conn *connection);
extern void tcp_send_rst(void *header, void *packet, void *base, int d);

int find_specific_socket(void *header, void *packet, void *a2) {
    Conn *c = find_socket(header, packet);
    if (c != 0) {
        if (c->f8 == 1) {
            dt_syn_LISTEN(header, packet, c);
        } else if ((unsigned char)(c->f8 + 253) <= 1) {
            c->f28 = c->f28 - 1;
            dt_syn_LISTEN(header, packet, c);
        } else {
            tcp_send_rst(header, packet, a2, 0);
        }
        return 1;
    }
    return 0;
}
