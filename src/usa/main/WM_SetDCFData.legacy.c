#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    int field_0;
    char *field_4;
} Context;

extern void WMi_SetCallbackTable(int index, int callback);
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern int WMi_SendCommand(int command, unsigned short count, int arg2, int arg3, int unused4, ...);

int WM_SetDCFData(int callback, const void *a1, void *data, unsigned int size) {
    Context *ctx = WMi_GetSystemWork();
    int result;
    int words[2];

    result = WMi_CheckStateEx(1, 11);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(ctx->field_4 + 0x10, 4);
    if (*(int *)(ctx->field_4 + 0x10) == 0) {
        return 3;
    }
    if (size > 0x5e4) {
        return 6;
    }
    DC_StoreRange(data, size);
    WMi_SetCallbackTable(0x12, callback);
    func_02094688(a1, words, 6);
    result = WMi_SendCommand(0x12, 4, words[0], words[1], (int)data, size);
    return result == 0 ? 2 : result;
}
