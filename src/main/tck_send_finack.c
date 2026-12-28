struct CpsSocket;
extern void tcp_send_handshake(struct CpsSocket *socket, int flags, int b);

void tck_send_finack(struct CpsSocket *connection, int b) {
    tcp_send_handshake(connection, 0x11, b);
}
