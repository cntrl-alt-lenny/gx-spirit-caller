/* WMi_SendCommandDirect: looks up a0 via WmGetCommandBuffer4Arm7 (returns char* per
 * its existing definition in WmGetCommandBuffer4Arm7.c-style callers); bails
 * with 8 if not found. Otherwise refreshes/registers it via 3
 * helpers and reports 8 or 2 depending on the last helper's sign. */

#include <nitro/os_cache.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

extern char *WmGetCommandBuffer4Arm7(int key);
extern void func_02094688(void *dst, unsigned int src, unsigned int len);
extern int data_021a8c50;

int WMi_SendCommandDirect(int a0, int a1) {
    char *result = WmGetCommandBuffer4Arm7(a0);
    int r;

    if (result == 0) {
        return 8;
    }

    func_02094688((void *)a0, (unsigned int)result, (unsigned int)a1);
    DC_StoreRange(result, a1);
    r = PXI_SendWordByFifo(0xa, (int)result, 0);
    OS_SendMessage(&data_021a8c50, result, 1);

    return (r < 0) ? 8 : 2;
}
