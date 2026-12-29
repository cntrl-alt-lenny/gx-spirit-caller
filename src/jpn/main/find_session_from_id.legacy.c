/* Server: looks up the session that the client names and takes its master secret. Sessions with an
 * address and port are those of a client. hasSessionId tells whether it was found. */
#include "../game/network_packets.h"
#include <nitro/os_irq.h>
#include <runtime/string.h>

#include "../game/cps.h"

void find_session_from_id(CpsSsl *ssl) {
    int i;
    int irq;
    CpsSslSession *session;

    irq = OS_DisableIrq();
    i = 0;
    session = gSslSessionCache;
    ssl->hasSessionId = 0;
    for (; i < CPS_SSL_SESSION_COUNT; i++, session++) {
        if (session->used != 0 && session->address == 0 && session->port == 0 &&
            memcmp(session->id, ssl->at74.sessionId, CPS_SSL_SESSION_ID_SIZE) == 0) {
            MI_CpuCopyBytes(session->masterSecret, ssl->masterSecret, CPS_SSL_SECRET_SIZE);
            ssl->hasSessionId = 1;
            break;
        }
    }
    OS_RestoreIrq(irq);
}
