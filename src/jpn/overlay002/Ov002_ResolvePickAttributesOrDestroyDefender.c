#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

struct State { char pad[0x5a8]; int phase,count; };
extern struct State gOv002_Chain;

/* The original forwards incoming r1; the matched callee ignores it. */
extern int Ov002_ResolveDestroyBattleDefender(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern void Ov002_QueueSetSlotCounter(int player,int slot,int value);
extern void Ov002_RequestCardPromptWithValue(int player,int effectId,int value);
extern void Ov002_RequestAttribute(int player,int effectId,int low,int high);
int Ov002_ResolvePickAttributesOrDestroyDefender(Ov002Effect *self, Ov002Effect *arg1) {
 if(self->event==20) return Ov002_ResolveDestroyBattleDefender(self,arg1);
 switch(gOv002_Chain.phase) {
 case 128: {
 int player=self->player;
 int slot=self->slot;
 int value=self->copy;
 Ov002CardWord *key = &gOv002_Duel.players[player&1].slots[slot].card;
 if(value!=key->index*2+key->player) return 0;
 if(gOv002_Duel.players[player&1].slots[slot].active==0) return 0;
 self->targets[0]=Ov002_CountInGrave(player,self->id);
 if(self->targets[0]==0) return 0;
 Ov002_RequestAttribute(self->player,self->id,self->targets[0],255);
 return 127;
 }
 case 127:
 Ov002_QueueSetSlotCounter(self->player,self->slot,gOv002_Duel.replyValues[0]);
 gOv002_Chain.count=1;
 return 126;
 case 126:
 for(;gOv002_Chain.count<6;gOv002_Chain.count++) {
 int player=self->player;
 if(gOv002_Duel.players[player&1].slots[self->slot].counter & (1<<gOv002_Chain.count)) {
 Ov002_RequestCardPromptWithValue(1-player,self->id,gOv002_Chain.count);
 gOv002_Chain.count++;
 return 126;
 }
 }
 return 0;
 }
 return 0;
}
