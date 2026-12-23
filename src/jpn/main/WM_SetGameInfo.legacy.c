#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

extern void WMi_SetCallbackTable(int,int);
extern int WMi_SendCommand(int,unsigned short,int,int,...);
extern unsigned char data_021a96e0[];
int WM_SetGameInfo(int a,void *b,unsigned int c,int d,unsigned short e,unsigned char f) {
 int r=WMi_CheckStateEx(2,7,9);
 if(r!=0) return r;
 if(b==0) return 6;
 if(c>0x70) return 6;
 MIi_CpuCopy16(b,data_021a96e0,c);
 DC_StoreRange(data_021a96e0,c);
 WMi_SetCallbackTable(0x18,a);
 r=WMi_SendCommand(0x18,5,(int)data_021a96e0,c,d,e,f);
 return r==0?2:r;
}
