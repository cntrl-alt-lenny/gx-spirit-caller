#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct Callback Callback;
extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommand(int command, unsigned short count, ...);

typedef struct {
    int f0;
    unsigned char *inner;
} Obj;

int WM_Disconnect(void (*callback)(Callback *), unsigned int index) {
    Obj *obj = WMi_GetSystemWork();
    int result = WMi_CheckStateEx(5, 7, 9, 8, 10, 11);

    if (result != 0) {
        return result;
    }
    if (*(unsigned short *)obj->inner == 7 || *(unsigned short *)obj->inner == 9) {
        if (index < 1 || index > 15) {
            return 6;
        }
        DC_InvalidateRange(obj->inner + 0x182, 2);
        if ((*(unsigned short *)(obj->inner + 0x182) & (1 << index)) == 0) {
            return 7;
        }
    } else {
        if (index != 0) {
            return 6;
        }
    }
    WMi_SetCallbackTable(13, (int)callback);
    result = WMi_SendCommand(13, 1, 1 << index);
    return result == 0 ? 2 : result;
}
