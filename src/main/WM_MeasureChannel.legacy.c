#include <nitro/wm.h>

typedef struct MeasureCallback MeasureCallback;
extern void WMi_SetCallbackTable(int index, int callback);
extern int WMi_SendCommandDirect(void *command, int size);

int WM_MeasureChannel(void (*callback)(MeasureCallback *), int a1, int a2, int a3,
    unsigned short a4) {
    int r;
    unsigned short buf[5];

    WMi_GetSystemWork();
    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0x1e, (int)callback);
    buf[0] = 0x1e;
    buf[1] = (unsigned short)a1;
    buf[2] = (unsigned short)a2;
    buf[3] = (unsigned short)a3;
    buf[4] = a4;
    r = WMi_SendCommandDirect(buf, 0xa);
    if (r == 0) {
        r = 2;
    }
    return r;
}
