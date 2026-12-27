#include <nitro/wm.h>

typedef struct {
    int field_0;
    int field_4;
    char pad_8[0x10 - 8];
    int field_10;
} Obj_0209f1b0_t;

extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, int count, int a2, int a3, int a4);

int WM_Enable(int callback) {
    Obj_0209f1b0_t *obj;
    int result = WMi_CheckStateEx(1, 0);

    if (result != 0) {
        return result;
    }

    WMi_SetCallbackTable(3, callback);
    obj = WMi_GetSystemWork();
    result = WMi_SendCommand(3, 3, obj->field_0, obj->field_4, obj->field_10);

    return (result == 0) ? 2 : result;
}
