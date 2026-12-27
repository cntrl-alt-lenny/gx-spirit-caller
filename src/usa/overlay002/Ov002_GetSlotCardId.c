#include "../game/ov002_duel.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_IsCardProhibited(int a, int b);
int Ov002_GetSlotCardId(int player, int slot) {
 int id;
 id = data_ov002_022cf08c.players[player & 1].slots[slot].card.id;
 if (slot <= 4) {
  if (id == 0x1a74) {
   id = Ov002_GetSlotEffectValue(player, slot, id);
   if (id == -1 || Ov002_IsCardProhibited(id, -1) != 0) return 0x1a74;
  }
  switch (id) {
  case 0x19a6: {
   unsigned f = data_ov002_022cf08c.players[player & 1].slots[slot].flags;
   int a = (f >> 6) & 1;
   int b = ((f >> 1) | (f >> 2)) & 1;
   int h = data_ov002_022cf08c.players[player & 1].slots[slot].active;
   int r = h & ~a;
   if (r & ~b) {
    if (Ov002_IsCardProhibited(0x18f9, -1) == 0) return 0x18f9;
   }
   break;
  }
  case 0x19bc: {
   unsigned f = data_ov002_022cf08c.players[player & 1].slots[slot].flags;
   int a = (f >> 6) & 1;
   int b = ((f >> 1) | (f >> 2)) & 1;
   int h = data_ov002_022cf08c.players[player & 1].slots[slot].active;
   int r = h & ~a;
   if (r & ~b) {
    if (Ov002_IsCardProhibited(0x18f6, -1) == 0) return 0x18f6;
   }
   break;
  }
  }
 }
 return id;
}
