/* The client's side of the handshake: a short one when the server resumes our session, else the
 * key exchange. Returns 0 when established, 1 on failure. */
#include "../game/cps.h"

extern void send_client_hello(CpsSocket *socket);
extern void send_client_key_exchange(CpsSocket *socket);
extern void create_master_secret(CpsSsl *ssl);
extern void cache_session(CpsSsl *ssl, unsigned int address, unsigned int port);

int ssl_connect_try(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;
    int state;

    send_client_hello(socket);

next:
    state = parse_record(socket);
    if (state == CPS_SSL_FAILED) {
        return 1;
    }
    if (state == CPS_SSL_SERVER_HELLO_DONE) {
        goto answer;
    }
    if (ssl->resumed == 0) {
        goto next;
    }

answer:
    if (ssl->resumed == 0) {
        goto exchange;
    }

    create_key_block(ssl);
    if (mustget_change_cipher_spec_and_finished(socket) != 0) {
        return 1;
    }
    send_change_cipher_spec_and_finished(socket);
    goto done;

exchange:
    send_client_key_exchange(socket);
    create_master_secret(ssl);
    if (ssl->hasSessionId != 0) {
        cache_session(ssl, socket->remoteAddress, socket->remotePort);
    }

    create_key_block(ssl);
    send_change_cipher_spec_and_finished(socket);
    if (mustget_change_cipher_spec_and_finished(socket) != 0) {
        return 1;
    }

done:
    ssl->state = CPS_SSL_ESTABLISHED;
    return 0;
}
