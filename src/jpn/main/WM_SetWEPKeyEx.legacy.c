/* WM_SetWEPKeyEx: Style A epilogue (sub sp #4 + pop{regs,lr}+bx lr) ->
 * legacy tier. Guard-chain then a WMi_SendCommand-family dispatch call, matching
 * the WM_SetParentParameter/WM_EndScan sibling shape.
 */

#include <nitro/os_cache.h>
#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int idx, int b);
extern int WMi_SendCommand(int a, int b, int c, int d, int e);

int WM_SetWEPKeyEx(int a0, int a1, int a2, int a3) {
    int r;

    r = WMi_CheckIdle();
    if (r != 0)
        return r;

    if ((unsigned int)a1 > 3)
        return 6;

    if (a1 != 0) {
        if (a3 == 0)
            return 6;
        DC_StoreRange((void *)a3, 0x50);
    }

    WMi_SetCallbackTable(0x27, a0);
    r = WMi_SendCommand(0x27, 3, a1, a3, a2);
    if (r == 0)
        r = 2;
    return r;
}
