#include <nitro/cps_hash.h>
#include <nitro/os_irq.h>

extern char data_021a0708[];
extern char data_021a0700[];

void CPS_SslAddRandomSeed(void *data, int size) {
    char localbuf[0x60];
    int irq;

    CPSi_sha1_init(localbuf);
    irq = OS_DisableIrq();

    CPSi_sha1_calc(localbuf, data_021a0708, 0x14);
    CPSi_sha1_calc(localbuf, data, size);
    CPSi_sha1_result(localbuf, data_021a0708);

    OS_RestoreIrq(irq);

    data_021a0700[0] = 1;
}
