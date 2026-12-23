/* tck_send_finack: thunk — `tcp_send_handshake(a, 0x11, b)`. */

extern int tcp_send_handshake(int a, int n, int b);

int tck_send_finack(int a, int b) {
    return tcp_send_handshake(a, 0x11, b);
}
