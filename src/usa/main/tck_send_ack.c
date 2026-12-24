/* tck_send_ack: thunk — `tcp_send_handshake(a, 0x10, b)`. */

extern void tcp_send_handshake(int a, int n, int b);

void tck_send_ack(int a, int b) {
    tcp_send_handshake(a, 0x10, b);
}
