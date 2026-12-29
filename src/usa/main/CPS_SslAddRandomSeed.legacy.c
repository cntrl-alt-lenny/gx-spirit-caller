#include "../game/secure_session.h"
#include <nitro/cps_hash.h>
#include <nitro/os_irq.h>

#include "../game/cps_threads.h"

extern char gCpsSslRandomSeed[];

void CPS_SslAddRandomSeed(void *data, int size) {
    char localbuf[0x60];
    int irq;

    CPSi_sha1_init(localbuf);
    irq = OS_DisableIrq();

    CPSi_sha1_calc(localbuf, gCpsSslRandomSeed, 0x14);
    CPSi_sha1_calc(localbuf, data, size);
    CPSi_sha1_result(localbuf, gCpsSslRandomSeed);

    OS_RestoreIrq(irq);

    gCpsSslRandomSeeded[0] = 1;
}
