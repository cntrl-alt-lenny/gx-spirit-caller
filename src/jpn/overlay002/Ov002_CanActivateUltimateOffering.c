#include "../game/ov002_duel.h"

struct Node { u16 kind; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2; u16 pad4:6; u16 code:9; u16 rest4:1; };
struct History { u16 pad:6; u16 code:9; u16 rest:1; char tail[22]; };
struct Global { char pad[0x484]; int count; };

extern struct Global data_ov002_022ce1a8;
extern struct History data_ov002_022ce4ac[];
extern int Ov002_GetNormalSummonOrSetMask(int player, int copy);
int Ov002_CanActivateUltimateOffering(struct Node *self) {
 int active;
 int i, count;
 if (data_ov002_022cf08c.turnPlayer == self->owner) {
  active = data_ov002_022cf08c.phase == 2 || data_ov002_022cf08c.phase == 4;
 } else { active = data_ov002_022cf08c.phase == 3; }
 if (active && data_ov002_022cf08c.players[self->owner & 1].lifePoints > 500) {
  count = 0;
  i=0;
  if (i < data_ov002_022cf08c.players[self->owner & 1].handCount) do {
   if (Ov002_GetNormalSummonOrSetMask(self->owner, data_ov002_022cf08c.players[self->owner & 1].hand[i].player + (data_ov002_022cf08c.players[self->owner & 1].hand[i].index << 1))) count++;
   i++; } while (i < data_ov002_022cf08c.players[self->owner & 1].handCount);
  if (count != 0) {
   for (i=data_ov002_022ce1a8.count-1; i>=0; i--) {
    if (data_ov002_022ce4ac[i].code != self->code) break;
    count--;
   }
   if (count != 0) return 2;
  }
 }
 return self->mode != 3;
}
