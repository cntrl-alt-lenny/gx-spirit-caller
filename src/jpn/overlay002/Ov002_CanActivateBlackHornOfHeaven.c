#include "../game/ov002_duel.h"

struct Info { unsigned low:9; unsigned player:1; unsigned slot:4; unsigned mid:2; unsigned flip:1; unsigned rest:15; };
struct node {
 u16 kind;
 u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
 char pad4[16];
 struct Info info;
};

struct Ov002Effect;
int Ov002_CanActivateBlackHornOfHeaven(struct node *self, struct Ov002Effect *arg1) {
 if (arg1) return 0;
 if (self->category == 0x21) {
  int player = self->info.player;
  if ((player ^ self->info.flip) == self->owner) return 0;
  return gOv002_Duel.players[player & 1].slots[self->info.slot].card.id != 0;
 }
 return 0;
}
