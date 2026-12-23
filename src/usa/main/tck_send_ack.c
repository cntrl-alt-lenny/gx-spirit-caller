/* tck_send_ack: thunk — `tcp_send_handshake(a, 0x10, b)`. */

extern int tcp_send_handshake(int a, int n, int b);

int tck_send_ack(int a, int b) {
    return tcp_send_handshake(a, 0x10, b);
}
