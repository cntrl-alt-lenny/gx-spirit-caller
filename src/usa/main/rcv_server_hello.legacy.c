/* Reads the server's hello. When it gives back the session id we sent, the session is resumed;
 * otherwise the old session is forgotten, and a new id, if there is one, is kept: 32 bytes are
 * copied whatever length it has. */
#include "../game/network_packets.h"
#include "../game/secure_session.h"
#include <runtime/string.h>

#include "../game/cps.h"

void rcv_server_hello(CpsSsl *ssl, u8 *p) {
    unsigned int offered;
    unsigned int length;

    /* The protocol version is not looked at. */
    p += 2;
    MI_CpuCopyBytes(p, ssl->serverRandom, CPS_SSL_RANDOM_SIZE);
    p += CPS_SSL_RANDOM_SIZE;
    offered = ssl->hasSessionId;
    length = *p++;
    if (offered && length == CPS_SSL_SESSION_ID_SIZE &&
        memcmp(ssl->at74.sessionId, p, CPS_SSL_SESSION_ID_SIZE) == 0) {
        ssl->resumed = 1;
    } else {
        if (offered) {
            purge_session(ssl);
        }
        if (length == 0) {
            ssl->hasSessionId = 0;
        } else {
            MI_CpuCopyBytes(p, ssl->at74.sessionId, CPS_SSL_SESSION_ID_SIZE);
            ssl->hasSessionId = 1;
        }
        ssl->resumed = 0;
    }
    p += length;
    ssl->cipherSuite = (p[0] << 8) + p[1];
    ssl->state = CPS_SSL_SERVER_HELLO;
}
