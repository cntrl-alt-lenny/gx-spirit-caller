#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int,int);
extern int WMi_SendCommand(int,unsigned short,...);
int WM_SetBeaconIndication(int a,int b) {
 int r=WMi_CheckIdle();
 if(r!=0) return r;
 if(b!=0 && b!=1) return 6;
 WMi_SetCallbackTable(0x19,a);
 r=WMi_SendCommand(0x19,1,b);
 return r==0?2:r;
}
