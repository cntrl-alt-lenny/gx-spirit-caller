#include "../game/secure_session.h"
#include "../game/cps.h"

/* cache_session: store (g, key, port) in the 4-entry cache: reuse the entry
 * matching (key, port), else the first free one, else the oldest. */
#include <nitro/os_irq.h>
#include <nitro/os_time.h>



void cache_session(CpsSsl *g, unsigned int key, unsigned int port) {
    CpsSslSession *best;
    int irq;
    unsigned int now;
    int i;
    unsigned int best_age;
    CpsSslSession *e;

    irq = OS_DisableIrq();
    now = (unsigned int)(OS_GetTick() >> 16);
    best = gSslSessionCache;
    best_age = 0;
    i = 0;
    e = gSslSessionCache;
    for (; i < 4; i++, e++) {
        if (e->used != 0 && key != 0 && key == e->address && port != 0 && port == e->port) {
            best = e;
            break;
        }
        if (best_age != 0xffffffff) {
            if (e->used == 0) {
                best_age = 0xffffffff;
                best = e;
            } else {
                unsigned int age = now - e->tick;

                if (age > best_age) {
                    best_age = age;
                    best = e;
                }
            }
        }
    }
    MI_CpuCopyBytes((char *)g + 0x74, best, 0x20);
    MI_CpuCopyBytes(g, best->masterSecret, 0x30);
    best->tick = now;
    best->used = 1;
    best->address = key;
    best->port = port;
    OS_RestoreIrq(irq);
}
