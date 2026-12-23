/* WM_GetLinkLevel: sibling of WM_ReadStatus (WMi_CheckInitialized early-out)
 * and WM_GetMPReceiveBufferSize/WMi_StartMP (WMi_GetSystemWork()->field_4 "node"
 * pointer, re-read fresh before each DC_InvalidateRange-guarded access).
 * WMi_GetSystemWork() is called ONCE and cached in "obj" (matching the
 * shipped sibling shape) -- obj->field_4 is re-read fresh at each
 * point since it's a value stored through the pointer, not the
 * pointer itself. Dispatches on the u16 tag at node[0]: tag 9 does
 * an extra validity check before falling through to the shared tag
 * 0xa/0xb tail that reads node[0xbc]. */

#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    char _pad_0[4];
    unsigned char *field_4;
} Obj_0209e450_t;

int WM_GetLinkLevel(void) {
    Obj_0209e450_t *obj = WMi_GetSystemWork();
    unsigned char *p;
    unsigned short tag;

    if (WMi_CheckInitialized() != 0) {
        return 0;
    }

    p = obj->field_4;
    DC_InvalidateRange(p, 2);

    p = obj->field_4;
    tag = *(unsigned short *)p;

    switch (tag) {
    case 9:
        DC_InvalidateRange(p + 0x182, 2);
        p = obj->field_4;
        if (*(unsigned short *)(p + 0x182) == 0) {
            return 0;
        }
        /* fallthrough */
    case 0xa:
    case 0xb:
        DC_InvalidateRange(p + 0xbc, 2);
        p = obj->field_4;
        return *(unsigned short *)(p + 0xbc);
    default:
        return 0;
    }
}
