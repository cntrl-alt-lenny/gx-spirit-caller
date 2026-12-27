/* WM_Initialize: guard via WM_Init(a0,a2); on success notifies
 * via WMi_SetCallbackTable(0,a1), then submits WMi_SendCommand(0,3,...) with
 * 3 fields of the WMi_GetSystemWork() singleton (field_0, field_4,
 * field_10 -- the last passed on the stack as the 5th arg),
 * translating a zero result to 2. */

#include <nitro/wm.h>

typedef struct Callback Callback;

typedef struct {
    int field_0;
    int field_4;
    char pad_8[0x10 - 8];
    int field_10;
} Obj_0209f070_t;

extern int WM_Init(int work, int a2);
extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, int count, int a2, int a3, int a4);

int WM_Initialize(void *buffer, void (*callback)(Callback *), int dma) {
    Obj_0209f070_t *obj;
    int result = WM_Init((int)buffer, dma);

    if (result != 0) {
        return result;
    }

    WMi_SetCallbackTable(0, (int)callback);
    obj = WMi_GetSystemWork();
    result = WMi_SendCommand(0, 3, obj->field_0, obj->field_4, obj->field_10);

    return (result == 0) ? 2 : result;
}
