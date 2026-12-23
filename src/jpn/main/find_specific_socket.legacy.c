/* find_specific_socket: find the connection for (a0, a1) and dispatch on its state. */
typedef struct {
    unsigned char _pad_00[8];
    unsigned char f8;
    unsigned char _pad_09[0x28 - 9];
    int f28;
} Conn;
extern Conn *find_socket(void *a0, void *a1);
extern void dt_syn_LISTEN(void *header, void *packet, Conn *c);
extern void tcp_send_rst(void *a, void *b, void *c, int d);

int find_specific_socket(void *a0, void *a1, void *a2) {
    Conn *c = find_socket(a0, a1);
    if (c != 0) {
        if (c->f8 == 1) {
            dt_syn_LISTEN(a0, a1, c);
        } else if ((unsigned char)(c->f8 + 253) <= 1) {
            c->f28 = c->f28 - 1;
            dt_syn_LISTEN(a0, a1, c);
        } else {
            tcp_send_rst(a0, a1, a2, 0);
        }
        return 1;
    }
    return 0;
}
