#include "game/secure_session.h"
#include "game/cps.h"

#include <nitro/os_irq.h>
#include <nitro/os_time.h>

#define AGE_OF_FREE 0xffffffff /* a free entry is taken before the oldest one */

/* Keeps the id and the master secret of a session for next time: in the entry with this address and
 * port, else in a free one, else in the oldest. */
void cache_session(CpsSsl *ssl, unsigned int address, unsigned int port) {
    CpsSslSession *best;
    int irq;
    unsigned int now;
    int i;
    unsigned int bestAge;
    CpsSslSession *entry;

    irq = OS_DisableIrq();
    now = (unsigned int)(OS_GetTick() >> 16);
    best = gSslSessionCache;
    bestAge = 0;
    i = 0;
    entry = gSslSessionCache;
    for (; i < CPS_SSL_SESSION_COUNT; i++, entry++) {
        if (entry->used != 0 && address != 0 && address == entry->address && port != 0 &&
            port == entry->port) {
            best = entry;
            break;
        }
        if (bestAge != AGE_OF_FREE) {
            if (entry->used == 0) {
                bestAge = AGE_OF_FREE;
                best = entry;
            } else {
                unsigned int age = now - entry->tick;

                if (age > bestAge) {
                    bestAge = age;
                    best = entry;
                }
            }
        }
    }
    MI_CpuCopyBytes(ssl->at74.sessionId, best->id, CPS_SSL_SESSION_ID_SIZE);
    MI_CpuCopyBytes(ssl->masterSecret, best->masterSecret, CPS_SSL_SECRET_SIZE);
    best->tick = now;
    best->used = 1;
    best->address = address;
    best->port = port;
    OS_RestoreIrq(irq);
}
