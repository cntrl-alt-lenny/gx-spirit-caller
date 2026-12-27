#include "../game/ov002_duel.h"

struct Node {
 u16 f0;
 u16 player:1; u16 slot:5; u16 rest2:10;
 u16 rest4:6; u16 value:9; u16 top4:1;
};
struct State { char pad[0x5a8]; int phase; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern int Ov002_AskForCoinChoice(int text);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern void func_ov002_021d92f0(int a,int b,int c);
extern void Ov002_RequestCoinToss(int player,int slot,int count,int prediction);
int Ov002_ResolveLoseCounterOnCoinResult(struct Node *self) {
 int player=self->player;
 int slot=self->slot;
 Ov002CardWord *key = &data_ov002_022cf08c.players[player&1].slots[slot].card;
 if(self->value != key->index*2+key->player) return 0;
 if(data_ov002_022cf08c.players[player&1].slots[slot].active==0) return 0;
 switch(data_ov002_022ce1a8.phase) {
 case 128:
  if(data_ov002_022cd664[player]==1) data_ov002_022cf08c.dialogResult=Ov002_Random(2);
  else Ov002_AskForCoinChoice(0x38);
  return 127;
 case 127:
  Ov002_RequestCoinToss(player,slot,1,data_ov002_022cf08c.dialogResult);
  return 126;
 case 126:
  if(data_ov002_022cf08c.replyValues[1]==0) func_ov002_021d92f0(player,slot,-1);
  return 0;
 }
 return 0;
}
