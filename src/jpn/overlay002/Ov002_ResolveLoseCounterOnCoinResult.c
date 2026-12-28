#include "../game/ov002_duel.h"

struct Node {
 u16 f0;
 u16 player:1; u16 slot:5; u16 rest2:10;
 u16 rest4:6; u16 value:9; u16 top4:1;
};
struct State { char pad[0x5a8]; int phase; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern int Ov002_AskForCoinChoice(int text);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_QueueChangeUncappedCounters(int a,int b,int c);
extern void Ov002_RequestCoinToss(int player,int slot,int count,int prediction);
int Ov002_ResolveLoseCounterOnCoinResult(struct Node *self) {
 int player=self->player;
 int slot=self->slot;
 Ov002CardWord *key = &gOv002_Duel.players[player&1].slots[slot].card;
 if(self->value != key->index*2+key->player) return 0;
 if(gOv002_Duel.players[player&1].slots[slot].active==0) return 0;
 switch(gOv002_Chain.phase) {
 case 128:
  if(gOv002_PlayerTypes[player]==1) gOv002_Duel.dialogResult=Ov002_Random(2);
  else Ov002_AskForCoinChoice(0x38);
  return 127;
 case 127:
  Ov002_RequestCoinToss(player,slot,1,gOv002_Duel.dialogResult);
  return 126;
 case 126:
  if(gOv002_Duel.replyValues[1]==0) Ov002_QueueChangeUncappedCounters(player,slot,-1);
  return 0;
 }
 return 0;
}
