/* The server's side of the handshake: a short one when send_server_hello resumes a session, else
 * with the client's key. Returns 0 when it is done, 1 on failure. */
#include "../game/network_packets.h"
#include "../game/secure_session.h"
#include "../game/cps.h"

int ssl_listen_try(CpsSocket *socket) {
    if (parse_record(socket) != CPS_SSL_CLIENT_HELLO) {
        return 1;
    }
    if (send_server_hello(socket) != 0) {
        create_key_block(socket->ssl);
        send_change_cipher_spec_and_finished(socket);
        if (mustget_change_cipher_spec_and_finished(socket) != 0) {
            return 1;
        }
    } else {
        if (parse_record(socket) != CPS_SSL_CLIENT_KEY) {
            return 1;
        }
        if (mustget_change_cipher_spec_and_finished(socket) != 0) {
            return 1;
        }
        send_change_cipher_spec_and_finished(socket);
    }
    return 0;
}
