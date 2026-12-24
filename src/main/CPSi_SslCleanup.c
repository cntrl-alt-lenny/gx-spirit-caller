/* CPSi_SslCleanup: clears the 0x170 bytes at data_021a071c. */
#include <nitro/mi.h>

extern char data_021a071c[];

void CPSi_SslCleanup(void) {
    MI_CpuFill8(data_021a071c, 0, 0x170);
}
