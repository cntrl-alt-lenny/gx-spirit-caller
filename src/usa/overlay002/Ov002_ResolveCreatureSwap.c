#include "../game/ov002_duel.h"

typedef struct {
 u16 f0;
 u16 flag0:1; u16 field:5; u16 :10;
} Card021c1e44;
struct State { char pad[0x5a8]; int mode, first, second; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CanActivateEffect(void *p, void *q);
extern void func_ov002_0226af44(int arg0, int arg1, int arg2);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_CanChangeControl(int a, int b, int c);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueSwapSlots(int a, int b, int c);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);
int Ov002_ResolveCreatureSwap(Card021c1e44 *self, void *q) {
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  return Ov002_CanActivateEffect(self,q) ? 0x7f : 0;
 case 0x7f:
  func_ov002_0226af44(self->flag0,self->f0,self->flag0);
  return 0x7e;
 case 0x7e:
  data_ov002_022ce1a8.first = (data_ov002_022cf08c.replyValues[0] >> 8) & 0xff;
  func_ov002_0226af44(1-self->flag0,self->f0,self->flag0);
  return 0x7d;
 case 0x7d:
  data_ov002_022ce1a8.second = (data_ov002_022cf08c.replyValues[0] >> 8) & 0xff;
  return 0x7c;
 case 0x7c:
  if (func_ov002_021c1d64(self,self->flag0,data_ov002_022ce1a8.first)) return 0;
  if (!Ov002_CanChangeControl(self->flag0,data_ov002_022ce1a8.first,self->f0)) return 0;
  if (func_ov002_021c1d64(self,1-self->flag0,data_ov002_022ce1a8.second)) return 0;
  if (!Ov002_CanChangeControl(1-self->flag0,data_ov002_022ce1a8.second,self->f0)) return 0;
  Ov002_QueueAddSlotEffect(self->flag0,data_ov002_022ce1a8.first,self->f0,5,(u16)(1-self->flag0));
  Ov002_QueueAddSlotEffect(1-self->flag0,data_ov002_022ce1a8.second,self->f0,5,self->flag0);
  Ov002_QueueSwapSlots(self->flag0,(u16)((u8)self->flag0 | ((u8)data_ov002_022ce1a8.first << 8)),(u16)((u8)(1-self->flag0) | ((u8)data_ov002_022ce1a8.second << 8)));
  return 0x7b;
 case 0x7b:
  Ov002_QueueSetSlotFlag(self->flag0,data_ov002_022ce1a8.first,0x15,1);
  Ov002_QueueSetSlotFlag(1-self->flag0,data_ov002_022ce1a8.second,0x15,1);
  return 0;
 default: return 0;
 }
}
