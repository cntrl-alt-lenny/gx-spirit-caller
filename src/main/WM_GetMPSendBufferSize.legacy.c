/* WM_GetMPSendBufferSize: sibling of WM_GetLinkLevel (same WMi_GetSystemWork()->
 * field_4 "node" pattern, obj cached once). Bails 0 on
 * WMi_CheckStateEx(2,7,8) failure or node[0xc]==1; otherwise returns
 * node[0x3c] (u16) rounded up to the next multiple of 0x20. */

#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    char _pad_0[4];
    unsigned char *field_4;
} Obj_0209e710_t;

int WM_GetMPSendBufferSize(void) {
    Obj_0209e710_t *obj = WMi_GetSystemWork();
    unsigned char *p;
    int v;
    unsigned short h;

    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }

    p = obj->field_4;
    DC_InvalidateRange(p + 0xc, 4);

    p = obj->field_4;
    v = *(int *)(p + 0xc);
    if (v == 1) {
        return 0;
    }

    DC_InvalidateRange(p + 0x3c, 4);
    p = obj->field_4;
    h = *(unsigned short *)(p + 0x3c);

    return (h + 0x1f) & ~0x1f;
}
