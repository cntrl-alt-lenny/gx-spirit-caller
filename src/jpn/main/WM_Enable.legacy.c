/* WM_Enable: sibling of WM_Initialize. guard via
 * WMi_CheckStateEx(1,0); on success notifies via WMi_SetCallbackTable(3,a0),
 * then submits WMi_SendCommand(3,3,...) with 3 fields of the
 * WMi_GetSystemWork() singleton, translating a zero result to 2. */

#include <nitro/wm.h>

typedef struct {
    int field_0;
    int field_4;
    char pad_8[0x10 - 8];
    int field_10;
} Obj_0209f1b0_t;

extern void WMi_SetCallbackTable(int a0, int a1);
extern int WMi_SendCommand(int a0, int a1, int a2, int a3, int a4);

int WM_Enable(int a0) {
    Obj_0209f1b0_t *obj;
    int result = WMi_CheckStateEx(1, 0);

    if (result != 0) {
        return result;
    }

    WMi_SetCallbackTable(3, a0);
    obj = WMi_GetSystemWork();
    result = WMi_SendCommand(3, 3, obj->field_0, obj->field_4, obj->field_10);

    return (result == 0) ? 2 : result;
}
