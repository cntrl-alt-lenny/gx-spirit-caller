#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int a, int b);
extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);
extern void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2);
extern void func_ov002_021d9054(int arg0, int arg1, int arg2);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02244efc(int a, u32 b);
void Ov002_QueueLinkSlots(int flag, u16 a, u16 b, int mode) {
 int p=(u8)a;
 int x=(u8)(a>>8);
 int q=(u8)b;
 int y=(u8)(b>>8);
 if(mode==10) {
  switch(data_ov002_022cf08c.players[p&1].slots[x].card.id) {
  case 0x13ea:
   Ov002_QueueSetSlotCounter(p,x,1-q);
   break;
  }
  func_ov002_021d9054(p,x,0);
 }
 Ov002_QueueCommand((u16)((flag?0x8000:0)|0x42),a,b,(u16)mode);
 {
 u32 f=data_ov002_022cf08c.players[q&1].slots[y].flags;
 int s=(f>>6)&1;
 int t=((f>>1)|(f>>2))&1;
 int h=data_ov002_022cf08c.players[q&1].slots[y].active;
 int r=h & ~s;
 if(r & ~t) {
  switch(Ov002_GetSlotCardId(q,y)) {
  case 0x13c3: {
   Ov002CardWord *c = &data_ov002_022cf08c.players[q&1].slots[y].card;
   int id=Ov002_GetSlotCardId(q,y);
   u16 index=(u16)(c->index*2+c->player);
   u32 packed=(((u32)q<<31)&0x80000000)|0x200000;
   packed |= 0x30000000;
   packed |= (y<<16)&0x1f0000;
   func_ov002_021e2fc4(packed|(u16)id,index,a|((u32)b<<16));
   break;
  }
  case 0x186b: Ov002_QueueSetSlotFlag(q,y,5,1); break;
  }
 }
 }
 func_ov002_02244efc(0x18,a|((u32)b<<16));
}
