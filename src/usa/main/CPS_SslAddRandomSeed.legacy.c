#include <nitro/cps_hash.h>
#include <nitro/os_irq.h>

extern char data_021a0628[];
extern char data_021a0620[];

void CPS_SslAddRandomSeed(void *a0, int a1) {
    char localbuf[0x60];
    int irq;

    CPSi_sha1_init(localbuf);
    irq = OS_DisableIrq();

    CPSi_sha1_calc(localbuf, data_021a0628, 0x14);
    CPSi_sha1_calc(localbuf, a0, a1);
    CPSi_sha1_result(localbuf, data_021a0628);

    OS_RestoreIrq(irq);

    data_021a0620[0] = 1;
}
