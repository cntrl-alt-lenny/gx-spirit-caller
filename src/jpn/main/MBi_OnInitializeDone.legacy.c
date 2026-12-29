#include "../game/download_values.h"

typedef union WmEvent WmEvent;
union WmEvent;
typedef void (*WmCallback)(union WmEvent *event);
extern int WM_SetIndCallback(WmCallback callback);
extern void Mb_ReportWirelessError(unsigned short cmd, int val);
extern int WM_SetLifeTime(int callback, int b, int c, int d, unsigned short e);
extern void Mb_HandleParentWirelessEvent(WmEvent *event);

void MBi_OnInitializeDone(void) {
    Mb_ReportWirelessError(0x80, WM_SetIndCallback(Mb_HandleParentWirelessEvent));
    Mb_ReportWirelessError(0x1d, WM_SetLifeTime((int)Mb_HandleParentWirelessEvent, gMbLifeTimeParam1[0], gMbLifeTimeParam2[0],
        gMbLifeTimeParam3[0], gMbWmLifeTimeLastArg[0]));
}
