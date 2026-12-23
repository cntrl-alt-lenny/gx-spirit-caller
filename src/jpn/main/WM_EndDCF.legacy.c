/* WM_EndDCF: sibling of WM_EndMP. guard via
 * WMi_CheckStateEx(1,0xb); bails 3 if node[0x10]==0; otherwise notifies
 * via WMi_SetCallbackTable(0x13,a0) and submits WMi_SendCommand(0x13,0),
 * translating a zero result to 2. */

#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    char _pad_0[4];
    unsigned char *field_4;
} Obj_0209f698_t;

extern void WMi_SetCallbackTable(int a0, int a1);
extern int WMi_SendCommand(int a0, int a1);

int WM_EndDCF(int a0) {
    Obj_0209f698_t *obj = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(1, 0xb);
    unsigned char *p;

    if (result != 0) {
        return result;
    }

    p = obj->field_4;
    DC_InvalidateRange(p + 0x10, 4);
    p = obj->field_4;
    if (*(int *)(p + 0x10) == 0) {
        return 3;
    }

    WMi_SetCallbackTable(0x13, a0);
    result = WMi_SendCommand(0x13, 0);

    return (result == 0) ? 2 : result;
}
