#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Req {
    u16 type;
    u16 pad;
    void *buf;
    char data[0x18];
    u32 w20;
    u16 pad2;
    u16 extra;
    u16 pad3;
} Req;

extern void WMi_SetCallbackTable(int index, int callback);
extern void func_02094688(void *src, void *dst, int n);
extern int WMi_SendCommandDirect(void *command, int size);

int WM_StartConnectEx(int callback, u16 *buf, void *src, u32 w, u16 extra) {
    Req req;
    char *st;
    int r;

    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    if (buf == 0) {
        return 6;
    }
    DC_StoreRange(buf, *buf << 1);
    st = WMi_GetSystemWork();
    *(u16 *)(st + 0x150) = 0;
    *(u32 *)(st + 0x14c) = 0;
    WMi_SetCallbackTable(0xc, callback);
    req.type = 0xc;
    req.buf = buf;
    if (src != 0) {
        func_02094688(src, req.data, 0x18);
    } else {
        MI_CpuFill8(req.data, 0, 0x18);
    }
    req.w20 = w;
    req.extra = extra;
    r = WMi_SendCommandDirect(&req, 0x28);
    if (r == 0) {
        r = 2;
    }
    return r;
}
