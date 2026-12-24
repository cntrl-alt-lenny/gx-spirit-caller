#include "../game/ov002_selection.h"

struct Phase { u32 phase:8; u32 rest:24; };
extern struct Phase data_ov002_022cd238;
extern int data_ov002_022cd664[];
extern struct { char pad[0xd70]; int a,b,c; } data_ov002_022d008c;
extern char data_ov002_022cf08c[];
extern void func_ov002_021ae320(int a,int b);
extern int Ov002_FindInHandById(int player,int arg1);
extern void Ov002_SendHandCardToGrave(void *a,void *b,void *c);
extern int Ov002_SendSlotToGraveByCardId(int p,int slot,int q,unsigned short v);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02270bb8(int player,int a,int b);
extern void Ov002_AiPickTarget(int a,int b,int (*cb)(int,int,int));
int func_ov002_02272fac(void) {
 switch(data_ov002_022cd220.phase) {
 case 0:
  if(data_ov002_022cd664[data_ov002_022cd220.player] == 1)
   Ov002_AiPickTarget(data_ov002_022cd220.player,data_ov002_022cd220.card,func_ov002_02270bb8);
  else {
   func_ov002_021ae320(data_ov002_022cd220.player,0x3a);
   func_ov002_02259204((int)func_ov002_02270bb8);
  }
  data_ov002_022cd238.phase++;
  return 0;
 case 1: {
  int c,b,a,index;
  if(Ov002_IsTargetPicked() == 0) return -1;
  a=data_ov002_022d008c.a;
  b=data_ov002_022d008c.b;
  c=data_ov002_022d008c.c;
  index=Ov002_FindInHandById(data_ov002_022cd220.player,0x15a3);
  func_ov002_021e2a4c();
  Ov002_SendSlotToGraveByCardId(a,b+c,0,0);
  Ov002_SendHandCardToGrave(data_ov002_022cd220.player,data_ov002_022cf08c+(data_ov002_022cd220.player & 1)*0x868+0x120+index*4,0);
  func_ov002_021e2b6c();
  data_ov002_022cd238.phase++;
  return 0;
 }
 case 2: return 1;
 }
 return 0;
}


