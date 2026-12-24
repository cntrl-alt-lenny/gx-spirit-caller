#include "../game/ov002_duel.h"

struct Node {
 u16 f0;
 u16 player:1; u16 slot:5; u16 kind:6; u16 rest2:4;
 u16 rest4:6; u16 value:9; u16 top4:1;
};

extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021c194c(int player,int slot,int id);
extern void func_ov002_0226b02c(int unused0,int unused1);
/* The fallback forwards incoming r1, unused by the one-argument C callee. */
extern int func_ov002_02216334(struct Node *self, int unused);
int func_ov002_02235988(struct Node *self, int arg1) {
 if (self->kind==6) {
  int player=self->player;
  int slot=self->slot;
  int value=self->value;
  Ov002CardWord *key = &data_ov002_022cf08c.players[player&1].slots[slot].card;
  if (value != key->index*2+key->player) return 0;
  func_ov002_021d58dc(player,slot,self->f0,5,(u16)(1-player));
  if (func_ov002_021c194c(self->player,self->slot,self->f0)) {
   func_ov002_0226b02c(self->player,self->slot);
  }
 } else {
  return func_ov002_02216334(self,arg1);
 }
 return 0;
}
