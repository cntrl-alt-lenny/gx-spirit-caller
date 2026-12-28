#include <nitro/os_cache.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

extern unsigned short *WmGetCommandBuffer4Arm7(void);
extern int gWmCommandBufferQueue;

int WMi_SendCommand(int command, unsigned short count, ...) {
    int *p;
    int i;
    int r;
    unsigned short *rec = WmGetCommandBuffer4Arm7();

    if (rec == 0) {
        return 8;
    }
    *rec = (unsigned short)command;
    p = (int *)(((int) &count) & ~3) + 1;
    for (i = 0; i < count; i++) {
        p++;
        ((int *)(rec + 2))[i] = p[-1];
    }
    DC_StoreRange(rec, 0x100);
    r = PXI_SendWordByFifo(0xa, (int)rec, 0);
    OS_SendMessage(&gWmCommandBufferQueue, rec, 1);
    return (r < 0) ? 8 : 2;
}
