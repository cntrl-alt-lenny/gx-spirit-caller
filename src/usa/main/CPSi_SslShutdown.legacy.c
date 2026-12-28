/* Sends the close_notify alert on an established connection and ends the SSL state. */
#include "../game/cps.h"

void CPSi_SslShutdown(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;

    if (ssl->state == CPS_SSL_ESTABLISHED) {
        u8 message[28];
        int length;

        message[0] = SSL_ALERT;
        message[1] = 3; /* version 3.0 */
        message[2] = 0;
        message[3] = 0; /* length 2 */
        message[4] = 2;
        message[5] = 1; /* warning */
        message[6] = 0; /* close_notify */
        length = make_ciphertext(ssl, message);
        CPSi_TcpWrite2Raw(message, length, NULL, 0, socket);
    }
    ssl->state = CPS_SSL_NONE;
}
