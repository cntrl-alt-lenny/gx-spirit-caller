#include <nitro/wcm.h>

typedef struct { unsigned short kind, state; } Event;
typedef struct { char pad[0x2170]; unsigned short flags; char pad2[0xee]; int state; unsigned int bits; char pad3[3]; unsigned char field; char pad4[0x16]; unsigned short field2; char pad5[0x74]; unsigned short value; } State;
extern State *data_021a07ac;
extern void WcmWmcbConnect(Event *self);
extern void WcmWmcbCommon(Event *self);
extern int WcmNotify(int a, int b, int c, int d);
extern int WM_StartConnectEx(void (*callback)(Event *), void *buffer, void *extra, int flag, unsigned short mode);
extern int WM_PowerOff(int a0);
#define G(off) (*(int *)((char *)data_021a07ac + (off)))
#define H(off) (*(unsigned short *)((char *)data_021a07ac + (off)))
#define B(off) (*(unsigned char *)((char *)data_021a07ac + (off)))
int WcmWcmbReset(Event *self) {
 int result;
 unsigned short value;
 if (self->state == 0) {
  data_021a07ac->field=0;
  data_021a07ac->field2=0;
  switch(data_021a07ac->state) {
  case 5: case 6:
   WcmSetPhase(3); return WcmNotify(1,0,0,0x8f5);
  case 7:
   WcmSetPhase(3); return WcmNotify(0,0,0,0x8fb);
  case 8:
   value=data_021a07ac->value; data_021a07ac->value=0;
   if (value == 0x12 && (data_021a07ac->flags&0x24)!=0x24) {
    unsigned short mode;
    int flag;
    data_021a07ac->flags|=0x24;
    mode=(data_021a07ac->bits&0xc0000)==0xc0000 ? 1 : 0;
    flag=(data_021a07ac->bits&0x30000)==0x30000 ? 0 : 1;
    result=WM_StartConnectEx(WcmWmcbConnect,(char *)data_021a07ac+0x2140,0,flag,mode);
    switch (result) { case 2: return result; case 8:
     WcmSetPhase(12); return WcmNotify(1,(int)((char *)data_021a07ac+0x2140),value,0x91c); case 3: default: WcmSetPhase(11); return WcmNotify(7,(int)((char *)data_021a07ac+0x2140),value,0x925); }
   }
   WcmSetPhase(3); return WcmNotify(1,(int)((char *)data_021a07ac+0x2140),value,0x92d);
  case 9: case 12:
   WcmSetPhase(3); return WcmNotify(0,(int)((char *)data_021a07ac+0x2140),1,0x935);
  case 10:
   WcmSetPhase(3); return WcmNotify(0,(int)((char *)data_021a07ac+0x2140),0,0x93c);
  case 13:
   result=WM_PowerOff((int)WcmWmcbCommon);
   switch(result) { case 2: return result; case 8: WcmSetPhase(12); return WcmNotify(1,0,0,0x94a); case 3: default: WcmSetPhase(11); return WcmNotify(7,0,0,0x953); }
  default:
   WcmSetPhase(11); return WcmNotify(7,0,data_021a07ac->state,0x959);
  }
 }
 WcmSetPhase(11); return WcmNotify(7,0,0,0x960);
}



