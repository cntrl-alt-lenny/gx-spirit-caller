#include "../game/ov002_duel.h"

struct Node { u16 kind; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2; u16 pad4:6; u16 code:9; u16 rest4:1; };
struct History { u16 pad:6; u16 code:9; u16 rest:1; char tail[22]; };
struct Global { char pad[0x484]; int count; };

extern struct Global gOv002_Chain;
extern struct History gOv002_ChainLinks_CopyFlags[];
extern int Ov002_GetNormalSummonOrSetMask(int player, int copy);
int Ov002_CanActivateUltimateOffering(struct Node *self) {
 int active;
 int i, count;
 if (gOv002_Duel.turnPlayer == self->owner) {
  active = gOv002_Duel.phase == 2 || gOv002_Duel.phase == 4;
 } else { active = gOv002_Duel.phase == 3; }
 if (active && gOv002_Duel.players[self->owner & 1].lifePoints > 500) {
  count = 0;
  i=0;
  if (i < gOv002_Duel.players[self->owner & 1].handCount) do {
   if (Ov002_GetNormalSummonOrSetMask(self->owner, gOv002_Duel.players[self->owner & 1].hand[i].player + (gOv002_Duel.players[self->owner & 1].hand[i].index << 1))) count++;
   i++; } while (i < gOv002_Duel.players[self->owner & 1].handCount);
  if (count != 0) {
   for (i=gOv002_Chain.count-1; i>=0; i--) {
    if (gOv002_ChainLinks_CopyFlags[i].code != self->code) break;
    count--;
   }
   if (count != 0) return 2;
  }
 }
 return self->mode != 3;
}
