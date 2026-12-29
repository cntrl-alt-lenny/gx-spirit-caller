/* Server: reads a ClientHello of major version 3, looks up the session it names and picks a
 * cipher suite. */
#include "../game/cps.h"

extern int version_ok(int major, int minor);
extern void find_session_from_id(CpsSsl *ssl);
extern u16 select_method(void *list, int count, int stride);

void client_hello(CpsSsl *ssl, u8 *p) {
    u8 *sessionId;
    u8 *end;
    int idLength;
    u16 suite;

    if (version_ok(p[0], p[1]) == 0) {
        return;
    }
    MI_CpuCopyBytes(p + 2, ssl->clientRandom, CPS_SSL_RANDOM_SIZE);
    idLength = p[0x22];
    sessionId = p + 0x23;
    if (idLength != CPS_SSL_SESSION_ID_SIZE) {
        ssl->hasSessionId = 0;
    } else {
        MI_CpuCopyBytes(sessionId, ssl->at74.sessionId, CPS_SSL_SESSION_ID_SIZE);
        find_session_from_id(ssl);
    }
    end = sessionId + idLength;
    {
        int high = sessionId[idLength];
        int low = end[1];
        int selected = select_method(end + 2, ((high << 8) + low) / 2, 2);

        suite = (u16)selected;
    }
    ssl->cipherSuite = suite;
    if (suite != 0) {
        ssl->state = CPS_SSL_CLIENT_HELLO;
    }
}
