#include "game/ov002_duel.h"

struct Node {
 u16 f0;
 u16 player:1; u16 slot:5; u16 rest2:10;
 u16 rest4:6; u16 value:9; u16 top4:1;
};
struct State { char pad[0x5a8]; int phase; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];

extern int func_ov002_021ae664(int x);
extern unsigned int func_ov002_021b00d0(unsigned int x);
extern void func_ov002_021d93e0(int a,int b,int c);
extern void func_ov002_0226b22c(int arg0,int arg1,int arg2,int arg3);
int func_ov002_02235948(struct Node *self) {
 int player=self->player;
 int slot=self->slot;
 Ov002CardWord *key = &data_ov002_022cf16c.players[player&1].slots[slot].card;
 if(self->value != key->index*2+key->player) return 0;
 if(data_ov002_022cf16c.players[player&1].slots[slot].active==0) return 0;
 switch(data_ov002_022ce288.phase) {
 case 128:
  if(data_ov002_022cd744[player]==1) data_ov002_022cf16c.dialogResult=func_ov002_021b00d0(2);
  else func_ov002_021ae664(0x38);
  return 127;
 case 127:
  func_ov002_0226b22c(player,slot,1,data_ov002_022cf16c.dialogResult);
  return 126;
 case 126:
  if(data_ov002_022cf16c.replyValues[1]==0) func_ov002_021d93e0(player,slot,-1);
  return 0;
 }
 return 0;
}
