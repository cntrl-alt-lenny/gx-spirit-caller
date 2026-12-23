/* WMi_SendCommand: allocate/lookup a record via WmGetCommandBuffer4Arm7(id), tag it
 * with id, then copy `count` trailing words (read past the `count`
 * parameter's own stack slot -- the caller's args beyond arg1) into the
 * record, arm it via DC_StoreRange/PXI_SendWordByFifo, and notify via
 * OS_SendMessage. Style A (sp2p3): taking &count's address forces the
 * full incoming-register spill.
 */

#include <nitro/os_cache.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

extern char *WmGetCommandBuffer4Arm7(int key);
extern int data_021a8d30;

int WMi_SendCommand(int arg0, unsigned short count, int arg2, int arg3, int unused4, int unused5) {
    int *p;
    int i;
    int r;
    char *rec = WmGetCommandBuffer4Arm7(arg0);

    if (rec == 0) {
        return 8;
    }
    *(unsigned short *)rec = (unsigned short)arg0;

    p = (int *)(((int)&count) & ~3) + 1;
    for (i = 0; i < count; i++) {
        p++;
        ((int *)(rec + 4))[i] = p[-1];
    }

    DC_StoreRange(rec, 0x100);
    r = PXI_SendWordByFifo(0xa, (int)rec, 0);
    OS_SendMessage(&data_021a8d30, rec, 1);
    return (r < 0) ? 8 : 2;
}
