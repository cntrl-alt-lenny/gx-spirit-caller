#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 row:5; u16 rest:10; u16 pad4:6; u16 value:9; u16 pad5:1; char pad6[14]; int key; };
struct State { char pad[0x5a8]; int step; int saved; };
typedef struct { unsigned short w0; unsigned short bit0:1; unsigned short pad1:13; unsigned short bit14:1; unsigned short pad15:1; } S021ff3bc;

extern struct State data_ov002_022ce1a8;

extern int func_ov002_021ff2cc(S021ff3bc *p, int unused1);
extern int Ov002_FindCard(int a);
extern int Card_IsMonster(int x);
extern int func_ov002_021c3304(int a,int b,int c);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void func_ov002_0227acc8(int side,void *p,int c,int d);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int func_ov002_0223967c(struct Self *self, int arg) {
 int packed,side,slot;
 if (self->value != data_ov002_022cf08c.players[self->player&1].slots[self->row].card.index*2 + data_ov002_022cf08c.players[self->player&1].slots[self->row].card.player) return 0;
 if (data_ov002_022cf08c.players[self->player&1].slots[self->row].active==0) return 0;
 switch(data_ov002_022ce1a8.step) {
 case 0x80:
  if(func_ov002_021ff2cc((S021ff3bc *)self,arg)==0) return 0;
  packed=Ov002_FindCard(self->key);
  side=packed&0xff;
  slot=(u16)((u32)packed>>16);
  if (((int)(u16)packed>>8&0xff)==0xe && Card_IsMonster(data_ov002_022cf08c.records[self->key].id)!=0 && func_ov002_021c3304(self->player,side,slot)!=0) {
   data_ov002_022ce1a8.saved=Ov002_FindFreeMonsterZone(self->player);
   func_ov002_0227acc8(self->player,&data_ov002_022cf08c.players[side&1].grave[slot],1,(u32)self->id<<16);
   return 0x7f;
  }
  return 0;
 case 0x7f:
  Ov002_QueueAddSlotEffect(self->player,data_ov002_022ce1a8.saved,(u16)((u8)self->player|((u8)self->row<<8)),7,0);
 }
 return 0;
}
