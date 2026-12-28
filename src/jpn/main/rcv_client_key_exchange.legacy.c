/* Server: decrypts the premaster secret, makes the master secret and the keys, and caches the
 * session. */
#include "../game/cps.h"

extern void decrypt_premaster_secret(u8 *out, u8 *in, CpsSslPrivateKey *key);
extern void create_master_secret(CpsSsl *ssl);
extern void cache_session(CpsSsl *ssl, unsigned int address, unsigned int port);

void rcv_client_key_exchange(CpsSsl *ssl, u8 *secret) {
    decrypt_premaster_secret(ssl->masterSecret, secret, ssl->privateKey);
    create_master_secret(ssl);
    cache_session(ssl, 0, 0);
    create_key_block(ssl);
    ssl->state = CPS_SSL_CLIENT_KEY;
}
