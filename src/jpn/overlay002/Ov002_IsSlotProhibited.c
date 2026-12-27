#include "../game/ov002_duel.h"

extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
int Ov002_IsSlotProhibited(int a, int b) {
 int i, j;
 if (data_ov002_022cf08c.players[a & 1].slots[b].card.id == 0) return 0;
 for (i=0; i<2; i++) {
  if (Ov002_IsUnaffectedBySpell(a,b,a != i) == 0) {
   Ov002Player *p = &data_ov002_022cf08c.players[i & 1];
   for (j=5; j<10; j++) {
    if (p->slots[j].card.id == 0x1368) {
     u32 f = p->slots[j].flags;
     u32 w = p->slots[j].active;
     if ((w & ~((f >> 6)&1)) & ~(((f >> 1)|(f >> 2))&1)) {
      if (Ov002_SlotMatchesCardId(a,b,p->slots[j].counter)) {
       Ov002CardWord *c = &data_ov002_022cf08c.players[a & 1].slots[b].card;
       if (Ov002_SlotHasEffectValue(i,j,0x1368,c->player+c->index*2) == 0) return 1;
      }
     }
    }
   }
  }
 }
 return 0;
}
