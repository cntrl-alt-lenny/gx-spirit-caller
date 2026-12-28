/* CPSi_SslCleanup: clears the 0x170 bytes at gSslSessionCache. */
#include <nitro/mi.h>

#include "../game/cps.h"

void CPSi_SslCleanup(void) {
    MI_CpuFill8(gSslSessionCache, 0, 0x170);
}
