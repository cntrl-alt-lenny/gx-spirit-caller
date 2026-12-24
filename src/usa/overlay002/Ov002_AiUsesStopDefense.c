#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1; } Node;

extern int Ov002_CanStillEnterBattlePhase(int x);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_GetSlotAttack(int a, int b);
extern void Ov002_ComputeCardStats(int a, int b, int *out);
int Ov002_AiUsesStopDefense(Node *self) {
 int out[11];
 int limit;
 int i;
 if (Ov002_CanStillEnterBattlePhase(self->side)==0) return 0;
 if (Ov002_CountMonsters(1-self->side)>0) {
  limit=0;
  for(i=0;i<5;i++) {
   if (data_ov002_022cf08c.players[self->side & 1].slots[i].card.id && data_ov002_022cf08c.players[self->side & 1].slots[i].value==0) {
    limit=limit>Ov002_GetSlotAttack(self->side,i)?limit:Ov002_GetSlotAttack(self->side,i);
   }
  }
  for(i=0;i<5;i++) {
   if (data_ov002_022cf08c.players[(1-self->side) & 1].slots[i].card.id && data_ov002_022cf08c.players[(1-self->side) & 1].slots[i].value!=0) {
    Ov002_ComputeCardStats(1-self->side,i,out);
    if(out[6]>=limit && out[5]<limit) return 1;
   }
  }
 }
 return 0;
}
