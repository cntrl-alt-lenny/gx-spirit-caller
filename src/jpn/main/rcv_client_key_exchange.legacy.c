/* Server: decrypts the premaster secret, makes the master secret and the keys, and caches the
 * session. */
#include "../game/network_packets.h"
#include "../game/secure_session.h"
#include "../game/cps.h"

void rcv_client_key_exchange(CpsSsl *ssl, u8 *secret) {
    decrypt_premaster_secret(ssl->masterSecret, secret, ssl->privateKey);
    create_master_secret(ssl);
    cache_session(ssl, 0, 0);
    create_key_block(ssl);
    ssl->state = CPS_SSL_CLIENT_KEY;
}
