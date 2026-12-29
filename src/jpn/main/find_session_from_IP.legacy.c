/* Looks up the cached session of a server by address and port. On a hit its ID and master secret
 * go into `ssl` and hasSessionId is 1, else 0. */
#include "../game/network_packets.h"
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

#include "../game/cps.h"

void find_session_from_IP(CpsSsl *ssl, u32 address, int port) {
    int irq;
    int i;

    irq = OS_DisableIrq();
    i = 0;
    ssl->hasSessionId = 0;
    do {
        CpsSslSession *session = &gSslSessionCache[i];

        if (session->used == 0) {
            continue;
        }
        if (session->address != address) {
            continue;
        }
        if (session->port != port) {
            continue;
        }
        MI_CpuCopyBytes(session->id, ssl->at74.sessionId, CPS_SSL_SESSION_ID_SIZE);
        MI_CpuCopyBytes(session->masterSecret, ssl->masterSecret, CPS_SSL_SECRET_SIZE);
        {
            long long tick = OS_GetTick();

            session->tick = (int)(tick >> 16);
        }
        ssl->hasSessionId = 1;
        break;
    } while (++i < CPS_SSL_SESSION_COUNT);
    OS_RestoreIrq(irq);
}
