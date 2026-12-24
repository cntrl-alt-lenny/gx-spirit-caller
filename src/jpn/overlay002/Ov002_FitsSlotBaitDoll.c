#include "../game/ov002_duel.h"

struct Self { u16 pad[2]; u16 unused:6; u16 value:9; u16 rest:1; };

extern int Ov002_IsTrapMonster(int a0, int a1);
int Ov002_FitsSlotBaitDoll(struct Self *self, int player, int index) {
 if (index == 10) return 0;
 if (index < 5) {
  if (Ov002_IsTrapMonster(player,index) == 0) return 0;
 }
 if (data_ov002_022cf08c.players[player & 1].slots[index].card.id == 0) return 0;
 if (data_ov002_022cf08c.players[player & 1].slots[index].active != 0) return 0;
 if ((data_ov002_022cf08c.players[player & 1].slots[index].flags >> 9)&1) return 0;
 return self->value != (data_ov002_022cf08c.players[player & 1].slots[index].card.index*2 + data_ov002_022cf08c.players[player & 1].slots[index].card.player);
}
