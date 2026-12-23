#include "../game/ov004_core.h"
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/g2.h>

typedef struct { u32 a,b; char pad8[0x14]; u32 low8:8; u32 :24; char pad20[4]; u32 :17; u32 mid4:4; u32 :11; char tail[12]; } state_t;
typedef struct { u32 f0,f4,f8,fc; u16 f10,f12; u16 f14:4, flag:1, rest:11; u16 f16; u32 px:7,py:7,mode:3,rest18:15; u32 a:8; u32 b:8; u32 :16; u32 f20,f24; } Obj;
typedef struct { unsigned int f_0,f_4; } Dims02001e94;
static inline void layers(volatile u32 *reg, u32 mask, int on) {
    u32 bits = (*reg & 0x1f00) >> 8;
    if (on) *reg = (*reg & ~0x1f00) | ((bits | mask) << 8);
    else *reg = (*reg & ~0x1f00) | ((bits & ~mask) << 8);
}
extern struct { char pad[0xbac]; int result; } data_02103fcc;
extern struct { char pad[0xa68]; u32 flags; } data_02104e6c;
extern char data_ov004_02209b28[],data_ov004_02209b40[],data_ov004_02209b58[],data_ov004_02209b70[],data_ov004_02291388[];
extern state_t data_02102bb0;
extern void func_02001ba8(u16 *,u16,u16);
extern void func_02001cec(state_t *,int,int);
extern void func_02001e74(Dims02001e94 *,u16 *,int,int);
extern void func_02004f3c(state_t *,const char *,void *,int,int,int);
extern int func_02005488(const char *,int);
extern void *func_02006bf0(void *,int,int);
extern void Task_Invoke(void *);
extern int func_0200886c(void);
extern void func_02009478(void *);
extern void PlayerTitle_Unlock(int);
extern int func_0201d428(Obj *);
extern void func_0201e564(Obj *);
extern char *func_0202c06c(int id);
extern int func_02034838(int,void *,int);
extern void func_0208e2f4(u16 *,int,int);
extern void func_ov004_021c9e10(int);
extern void func_ov004_021c9eec(void *,int,int,int,int);
extern void func_ov004_021ca418(void);
extern void func_ov004_021cddf0(int);
extern int func_ov004_021ce284(Ov004Record *);
extern int func_ov004_021d855c(char *);
extern void func_ov004_021d86ac(void *,const char *,int);
extern void func_ov004_021d8be4(void *);

void func_ov004_021ce3c8(void) {
 u16 pal[16];
 Obj a;
 Obj b;
 u16 packet;
 Ov004Scene *menu;
 int t;
 char *vram;
 void *task;
 Ov004Scene *self=&data_ov004_0220b2a0;
 data_ov004_0220b2a0.panelTimer[0]=data_ov004_0220b2a0.panelTimer[1]=0;
 if(data_ov004_0220b2a0.recordsChanged) {
  t=func_ov004_021ce284(&self->opponent);
  data_02103fcc.result=t;
  if(t>=0) {
   func_0208e2f4((u16 *)0x04001050,28,-16);
   GXx_SetMasterBrightness_((u16 *)0x0400106c,0);
   func_ov004_021d855c(data_ov004_02291388);
   func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(232),1);
   func_02009478(self->records);
   func_ov004_021d8be4(data_ov004_02291388);
   GXx_SetMasterBrightness_((u16 *)0x0400106c,-16);
   *(volatile u16 *)0x04001050=0;
  }
  self->recordsChanged=0;
 }
 func_ov004_021ca418();
 func_ov004_021cddf0(0);
 layers((volatile u32 *)0x04001000,15,0);
 func_02001ba8(pal,0x3860,0x779b);
 MIi_CpuCopyFast((int *)pal,(int *)0x05000400,32);
 *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & ~3)|1;
 *(volatile u32 *)0x04001018=0;
 *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & 0x43)|0x408;
 MIi_CpuClearFast(0,(void *)G2S_GetBG2CharPtr(),32);
 MIi_CpuClearFast(0,(void *)G2S_GetBG2ScrPtr(),0x800);
 if(data_ov004_0220b2a0.unk44) {
  *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c & ~3)|2;
  task=func_02006bf0(data_ov004_02209b28,4,0);
  func_0201d428(&a);
  a.f0=(u32)task;
  a.f14=7;
  a.fc=64;
  a.f8=0;
  a.f10=256;
  func_0201e564(&a);
  Task_Invoke(task);
 }
 *(volatile u16 *)0x0400100e=(*(volatile u16 *)0x0400100e & ~3)|3;
 *(volatile u32 *)0x0400101c=0;
 *(volatile u16 *)0x0400100e=(*(volatile u16 *)0x0400100e & 0x43)|0x684;
 MIi_CpuClearFast(0,G2S_GetBG3CharPtr(),64);
 if(data_ov004_0220b2a0.unk44) task=func_02006bf0(data_ov004_02209b40,4,0);
 else task=func_02006bf0(data_ov004_02209b58,4,0);
 func_0201d428(&b);
 b.f0=(u32)task;
 b.f14=8;
 b.fc=64;
 b.f8=0;
 b.mode=3;
 b.flag=1;
 b.f10=0;
 func_0201e564(&b);
 Task_Invoke(task);
 layers((volatile u32 *)0x04001000,12,1);
 func_ov004_021c9eec(&self->sprites,(int)data_ov004_02209b70,2,0xc00,1);
 func_ov004_021d855c(data_ov004_02291388);
 menu=&data_ov004_0220b2a0;
 if(menu->unk44==0) {
  int i;
  func_02001cec(&data_02102bb0,20,12);
  vram=(char *)G2S_GetBG2CharPtr()+0x1e20;
  MIi_CpuClearFast(0,vram,0x1e00);
  for (i = 0; i < 4; i++) {
   const char *text = func_0202c06c(i + 226);
   int x = (160 - func_02005488(text, 12)) / 2;
   if (x <= 0) x = 0;
   func_02004f3c(&data_02102bb0, text, vram, x + 1, 3 + 26 * i, 12);
  }
  func_02001e74((Dims02001e94 *)&data_02102bb0,(u16 *)((char *)G2S_GetBG2ScrPtr()+0x20c),241,0);
 }
 menu->unk234 =
 menu->unk224 =
 menu->unk228 =
 menu->unk220 =
 menu->unk22c =
 menu->unk230 =
 menu->unk238 = 0;
 menu->messageId=-1;
 func_ov004_021c9e10(233);
 packet=2;
 func_02034838(3,&packet,2);
 if(self->unk44) {
  if(data_02104e6c.flags&0x800000)return;
  PlayerTitle_Unlock(43);
  data_02104e6c.flags|=0x800;
  data_02104e6c.flags|=0x800000;
  func_0208e2f4((u16 *)0x04001050,28,-16);
  GXx_SetMasterBrightness_((u16 *)0x0400106c,0);
  func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(232),1);
  func_0200886c();
  func_ov004_021d8be4(data_ov004_02291388);
  GXx_SetMasterBrightness_((u16 *)0x0400106c,-16);
  *(volatile u16 *)0x04001050=0;
 } else func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(223),0);
}
