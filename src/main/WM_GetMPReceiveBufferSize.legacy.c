/* WM_GetMPReceiveBufferSize: fetches the singleton object from WMi_GetSystemWork(),
 * runs a check via WMi_CheckStateEx(2,7,8) (bail with 0 on failure),
 * refreshes several fields of obj->inner via DC_InvalidateRange(addr, len),
 * and returns a size/layout computation derived from inner->f_3e and
 * either inner->f_188's zero-ness or inner->f_f8's value.
 */
#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    unsigned char pad_4[4];
    char *inner;
} func_0209e628_Obj;

int WM_GetMPReceiveBufferSize(void) {
    func_0209e628_Obj *obj = (func_0209e628_Obj *)WMi_GetSystemWork();
    int isZero;
    unsigned short f3e;

    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }

    DC_InvalidateRange(obj->inner + 0xc, 4);

    if (*(int *)(obj->inner + 0xc) == 1) {
        return 0;
    }

    DC_InvalidateRange(obj->inner + 0x188, 2);

    isZero = (*(unsigned short *)(obj->inner + 0x188) == 0);

    DC_InvalidateRange(obj->inner + 0x3e, 2);

    f3e = *(unsigned short *)(obj->inner + 0x3e);

    if (isZero != 1) {
        return ((f3e + 0x51) & ~0x1f) << 1;
    }

    DC_InvalidateRange(obj->inner + 0xf8, 2);

    return (((f3e + 0xc) * (*(unsigned short *)(obj->inner + 0xf8)) + 0x29) & ~0x1f) << 1;
}
