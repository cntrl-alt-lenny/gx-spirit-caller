#include "../game/ov002_duel.h"

struct Node { u16 id; u16 player:1; u16 slot:5; u16 kind:6; u16 rest2:4; u16 pad4:6; u16 value:9; u16 top4:1; u16 f6; u16 count; };
struct State { char pad[0x5a8]; int phase,count; };
extern struct State data_ov002_022ce1a8;

/* The original forwards incoming r1; the matched callee ignores it. */
extern int func_ov002_02223c58(void *effect, int unused);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern void Ov002_QueueSetSlotCounter(int player,int slot,int value);
extern void Ov002_RequestCardPromptWithValue(int player,int effectId,int value);
extern void Ov002_RequestAttribute(int player,int effectId,int low,int high);
int Ov002_ResolvePickAttributesOrDestroyDefender(struct Node *self, int arg1) {
 if(self->kind==20) return func_ov002_02223c58(self,arg1);
 switch(data_ov002_022ce1a8.phase) {
 case 128: {
 int player=self->player;
 int slot=self->slot;
 int value=self->value;
 Ov002CardWord *key = &data_ov002_022cf08c.players[player&1].slots[slot].card;
 if(value!=key->index*2+key->player) return 0;
 if(data_ov002_022cf08c.players[player&1].slots[slot].active==0) return 0;
 self->count=Ov002_CountInGrave(player,self->id);
 if(self->count==0) return 0;
 Ov002_RequestAttribute(self->player,self->id,self->count,255);
 return 127;
 }
 case 127:
 Ov002_QueueSetSlotCounter(self->player,self->slot,data_ov002_022cf08c.replyValues[0]);
 data_ov002_022ce1a8.count=1;
 return 126;
 case 126:
 for(;data_ov002_022ce1a8.count<6;data_ov002_022ce1a8.count++) {
 int player=self->player;
 if(data_ov002_022cf08c.players[player&1].slots[self->slot].counter & (1<<data_ov002_022ce1a8.count)) {
 Ov002_RequestCardPromptWithValue(1-player,self->id,data_ov002_022ce1a8.count);
 data_ov002_022ce1a8.count++;
 return 126;
 }
 }
 return 0;
 }
 return 0;
}
