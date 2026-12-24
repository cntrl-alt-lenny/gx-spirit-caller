#include "../game/ov002_duel.h"

typedef struct {
 u16 id;
 u16 side:1; u16 slot:5; u16 rest:10;
 u16 pad4:2; u16 flag:1; u16 pad4a:3; u16 value:9; u16 pad4b:1;
} Obj;

extern unsigned int Ov002_Random(unsigned int x);
extern void Ov002_QueueCommand(u16 a0,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueShowTargetCopy(int arg0,int arg1,int arg2);
extern void Ov002_QueueSendCardId(int arg0,int arg1);
extern void Ov002_QueueShowHandCard(int arg0,int arg1);
int Ov002_ResolveInspection(Obj *self) {
 int idx;
 int id;
 Ov002CardWord *slot;
 if (self->flag) return 0;
 slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card;
 if (self->value != slot->index * 2 + slot->player) return 0;
 if (data_ov002_022cf08c.players[(1-self->side)&1].handCount != 0) {
  idx = Ov002_Random(data_ov002_022cf08c.players[(1-self->side)&1].handCount);
  id = data_ov002_022cf08c.players[(1-self->side)&1].hand[idx].id;
  Ov002_QueueCommand((u16)(((1-self->side) ? 0x8000 : 0) | 0x53),0,0,0);
  slot = data_ov002_022cf08c.players[(1-self->side)&1].hand;
  Ov002_QueueShowTargetCopy(1-self->side,0xb,slot[idx].index*2+slot[idx].player);
  Ov002_QueueSendCardId(1-self->side,id);
  slot = data_ov002_022cf08c.players[(1-self->side)&1].hand;
  Ov002_QueueShowHandCard(1-self->side,slot[idx].index*2+slot[idx].player);
 }
 return 0;
}
