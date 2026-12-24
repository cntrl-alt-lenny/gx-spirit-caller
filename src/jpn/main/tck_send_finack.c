/* tck_send_finack: thunk — `tcp_send_handshake(a, 0x11, b)`. */

extern void tcp_send_handshake(int a, int n, int b);

void tck_send_finack(int a, int b) {
    tcp_send_handshake(a, 0x11, b);
}
