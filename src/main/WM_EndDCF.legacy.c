#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    char _pad_0[4];
    unsigned char *field_4;
} Obj_0209f698_t;

extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, int count);

int WM_EndDCF(int callback) {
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

    WMi_SetCallbackTable(0x13, callback);
    result = WMi_SendCommand(0x13, 0);

    return (result == 0) ? 2 : result;
}
