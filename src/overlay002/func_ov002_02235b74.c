#include "game/ov002_duel.h"

struct Node { u16 id; u16 player:1; u16 slot:5; u16 kind:6; u16 rest2:4; u16 pad4:6; u16 value:9; u16 top4:1; u16 f6; u16 count; };
struct State { char pad[0x5a8]; int phase,count; };
extern struct State data_ov002_022ce288;

/* The original forwards incoming r1; the matched callee ignores it. */
extern int func_ov002_02223d48(void *arg0, int unused);
extern int Ov002_CountInGrave(int player,int id);
extern void Ov002_QueueSetSlotCounter(int flag,int arg1,int arg2);
extern void func_ov002_0226b0b0(int arg0,int arg1,int arg2);
extern void func_ov002_0226b0f0(int arg0,int arg1,int arg2,int arg3);
int func_ov002_02235b74(struct Node *self, int arg1) {
 if(self->kind==20) return func_ov002_02223d48(self,arg1);
 switch(data_ov002_022ce288.phase) {
 case 128: {
 int player=self->player;
 int slot=self->slot;
 int value=self->value;
 Ov002CardWord *key = &data_ov002_022cf16c.players[player&1].slots[slot].card;
 if(value!=key->index*2+key->player) return 0;
 if(data_ov002_022cf16c.players[player&1].slots[slot].active==0) return 0;
 self->count=Ov002_CountInGrave(player,self->id);
 if(self->count==0) return 0;
 func_ov002_0226b0f0(self->player,self->id,self->count,255);
 return 127;
 }
 case 127:
 Ov002_QueueSetSlotCounter(self->player,self->slot,data_ov002_022cf16c.replyValues[0]);
 data_ov002_022ce288.count=1;
 return 126;
 case 126:
 for(;data_ov002_022ce288.count<6;data_ov002_022ce288.count++) {
 int player=self->player;
 if(data_ov002_022cf16c.players[player&1].slots[self->slot].counter & (1<<data_ov002_022ce288.count)) {
 func_ov002_0226b0b0(1-player,self->id,data_ov002_022ce288.count);
 data_ov002_022ce288.count++;
 return 126;
 }
 }
 return 0;
 }
 return 0;
}
