#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct Callback Callback;
typedef struct {
    char _pad_0[4];
    unsigned char *field_4;
} Obj_0209f21c_t;

extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, int count);

int WM_EndMP(void (*callback)(Callback *)) {
    Obj_0209f21c_t *obj = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(2, 9, 0xa);
    unsigned char *p;

    if (result != 0) {
        return result;
    }

    p = obj->field_4;
    DC_InvalidateRange(p + 0xc, 4);
    p = obj->field_4;
    if (*(int *)(p + 0xc) == 0) {
        return 3;
    }

    WMi_SetCallbackTable(0x10, (int)callback);
    result = WMi_SendCommand(0x10, 0);

    return (result == 0) ? 2 : result;
}
