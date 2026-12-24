#include "../game/ov002_duel.h"

typedef struct {
 u16 id;
 u16 side:1; u16 slot:5; u16 rest:10;
 u16 pad4:2; u16 flag:1; u16 pad4a:3; u16 value:9; u16 pad4b:1;
} Obj;

extern unsigned int func_ov002_021afff0(unsigned int x);
extern void func_ov002_021d46ac(u16 a0,u16 a1,u16 a2,u16 a3);
extern void func_ov002_021d86b4(int arg0,int arg1,int arg2);
extern void func_ov002_021df618(int arg0,int arg1);
extern void func_ov002_021e269c(int arg0,int arg1);
int func_ov002_022198b8(Obj *self) {
 int idx;
 int id;
 Ov002CardWord *slot;
 if (self->flag) return 0;
 slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card;
 if (self->value != slot->index * 2 + slot->player) return 0;
 if (data_ov002_022cf08c.players[(1-self->side)&1].handCount != 0) {
  idx = func_ov002_021afff0(data_ov002_022cf08c.players[(1-self->side)&1].handCount);
  id = data_ov002_022cf08c.players[(1-self->side)&1].hand[idx].id;
  func_ov002_021d46ac((u16)(((1-self->side) ? 0x8000 : 0) | 0x53),0,0,0);
  slot = data_ov002_022cf08c.players[(1-self->side)&1].hand;
  func_ov002_021d86b4(1-self->side,0xb,slot[idx].index*2+slot[idx].player);
  func_ov002_021df618(1-self->side,id);
  slot = data_ov002_022cf08c.players[(1-self->side)&1].hand;
  func_ov002_021e269c(1-self->side,slot[idx].index*2+slot[idx].player);
 }
 return 0;
}
