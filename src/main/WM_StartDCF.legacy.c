#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    int pad[4];
    int state;
} Shared;

typedef struct {
    int pad;
    Shared *shared;
} Context;

extern void WMi_SetCallbackTable(int idx, int b);
/* The original supplies four arguments; the fifth definition parameter is unused. */
extern int WMi_SendCommand();

int WM_StartDCF(int arg0, void *buffer, unsigned int size) {
    Context *ctx = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(1, 8);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&ctx->shared->state, 4);
    if (ctx->shared->state == 1) {
        return 3;
    }
    if (size < 0x10) {
        return 6;
    }
    if (buffer == 0) {
        return 6;
    }
    DC_StoreRange(buffer, size);
    WMi_SetCallbackTable(0x11, arg0);
    result = WMi_SendCommand(0x11, 2, buffer, size);
    if (result == 0) {
        result = 2;
    }
    return result;
}
