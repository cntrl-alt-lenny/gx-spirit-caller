#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; u16 f4, f6, index, count; };
struct State { char pad[0x5a8]; int phase, total; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int Ov002_AskYesNo(int x);
extern void Ov002_OpenCardList(int,int,int,int);
extern u32 *func_ov002_021aff6c(int id);
extern u32 func_ov002_021b4538(u32 x);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DestroySlots(int a,int b);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern int Ov002_GetFittingSlots(void *self);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int Ov002_ResolveBigWaveSmallWave(struct Self *self) {
 int n;
 switch(data_ov002_022ce1a8.phase) {
 case 0x80:
  n=Ov002_GetFittingSlots(self);
  n=func_ov002_021b4538(n & Ov002_DestroySlots((int)self,n));
  if(n==0) return 0;
  if(Ov002_CanSpecialSummon(self->side)==0) return 0;
  self->count=n;
  return 0x7f;
 case 0x7f:
  n=Ov002_ListCards(self->side,self->id,0);
  if(n>=Ov002_CountFreeMonsterZones(self->side)) n=Ov002_CountFreeMonsterZones(self->side);
  if(n!=0) {
   int count=self->count;
   if(count>=n) count=n;
   self->count=count;
   if(data_ov002_022cd664[self->side]==1) data_ov002_022cf08c.dialogResult=1;
   else Ov002_AskYesNo(0x2f);
   return 0x7e;
  }
  func_ov002_021ae320(self->side,0x122);
  return 0;
 case 0x7e:
  if(data_ov002_022cf08c.dialogResult==0) return 0;
  func_ov002_021ae320(self->side,0x11d);
  return 0x7d;
 case 0x7d:
  Ov002_OpenCardList(self->side,(self->count>=0x20?0x20:self->count)+0x27,self->id,0);
  return 0x7c;
 case 0x7c:
  func_ov002_021e2a4c();
  data_ov002_022ce1a8.total=data_ov002_022cf08c.dialogResult;
  self->index=0;
 case 0x7b:
  if(self->index<data_ov002_022ce1a8.total) {
   u32 *p=func_ov002_021aff6c(self->index+1);
   func_ov002_0227acc8(self->side,p,1,self->id<<16);
   self->index++;
   return 0x7b;
  }
  func_ov002_021e2b6c();
  return 0;
 }
 return 0;
}
