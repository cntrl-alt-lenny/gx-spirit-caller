#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int, int);
/* The original passes trailing record words beyond the callee's four named parameters. */
extern int WMi_SendCommand(int, unsigned short, int, int, ...);
int WM_SetLifeTime(int a, int b, int c, int d, unsigned short e) {
 int r = WMi_CheckIdle();
 if (r != 0) return r;
 WMi_SetCallbackTable(0x1d, a);
 r = WMi_SendCommand(0x1d, 4, b, c, d, e);
 return r == 0 ? 2 : r;
}
