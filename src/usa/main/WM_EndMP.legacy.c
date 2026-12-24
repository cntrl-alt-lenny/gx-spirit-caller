/* WM_EndMP: sibling of WM_GetLinkLevel/WM_GetMPSendBufferSize family (WMi_GetSystemWork()
 * ->field_4 node). guard via WMi_CheckStateEx(2,9,0xa); bails 3 if
 * node[0xc]==0; otherwise notifies via WMi_SetCallbackTable(0x10,a0) and
 * submits WMi_SendCommand(0x10,0), translating a zero result to 2. */

#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct Callback Callback;
typedef struct {
    char _pad_0[4];
    unsigned char *field_4;
} Obj_0209f21c_t;

extern void WMi_SetCallbackTable(int a0, int a1);
extern int WMi_SendCommand(int a0, int a1);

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
