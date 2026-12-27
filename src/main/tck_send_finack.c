extern void tcp_send_handshake(int connection, int flags, int b);

void tck_send_finack(int connection, int b) {
    tcp_send_handshake(connection, 0x11, b);
}
