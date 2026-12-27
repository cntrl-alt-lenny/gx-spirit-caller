/* WMi_StartParentEx: guard via WMi_CheckStateEx(1, 2), one accepted state; on
 * success zeroes two fields of the WMi_GetSystemWork() singleton,
 * runs WMi_SetCallbackTable(8,a0) and WMi_SendCommand(8,1,a1), translating a
 * zero result to 2. */

#include <nitro/wm.h>

typedef struct {
    char pad_0[0x14c];
    int field_14c;
    unsigned short field_150;
} Obj_0209ee20_t;

extern void WMi_SetCallbackTable(int index, void *callback);
extern int WMi_SendCommand(int command, unsigned short count, ...);

int WMi_StartParentEx(void *callback, int a1) {
    Obj_0209ee20_t *obj;
    int result = WMi_CheckStateEx(1, 2);

    if (result != 0) {
        return result;
    }

    obj = WMi_GetSystemWork();
    obj->field_150 = 0;
    obj->field_14c = 0;

    WMi_SetCallbackTable(8, callback);
    result = WMi_SendCommand(8, 1, a1);

    return (result == 0) ? 2 : result;
}
