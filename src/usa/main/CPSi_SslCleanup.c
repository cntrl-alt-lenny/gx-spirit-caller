/* CPSi_SslCleanup: clears the 0x170 bytes at data_021a063c. */
#include <nitro/mi.h>

extern char data_021a063c[];

void CPSi_SslCleanup(void) {
    MI_CpuFill8(data_021a063c, 0, 0x170);
}
