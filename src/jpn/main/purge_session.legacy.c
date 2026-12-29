#include "../game/secure_session.h"
#include <nitro/os_irq.h>
#include <runtime/string.h>

#include "../game/cps.h"

void purge_session(CpsSsl *ssl) {
    int i;
    int state;
    CpsSslSession *entry;

    state = OS_DisableIrq();
    entry = gSslSessionCache;
    for (i = 0; i < CPS_SSL_SESSION_COUNT; i++, entry++) {
        if (entry->used && memcmp(entry->id, ssl->at74.sessionId,
                CPS_SSL_SESSION_ID_SIZE) == 0) {
            entry->used = 0;
            break;
        }
    }
    OS_RestoreIrq(state);
}
