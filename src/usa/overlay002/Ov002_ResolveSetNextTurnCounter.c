#include "../game/ov002_duel.h"

struct Input { u16 card; u16 player:1; u16 row:5; u16 rest:10; u16 pad:6; u16 number:9; u16 rest4:1; };

extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
int Ov002_ResolveSetNextTurnCounter(struct Input *self) {
 int player=self->player;
 int row=self->row;
 Ov002Slot *slot = &data_ov002_022cf08c.players[player&1].slots[row];
 if (self->number != slot->card.index*2+slot->card.player) return 0;
 if (data_ov002_022cf08c.players[player&1].slots[row].active!=0) {
  Ov002_QueueSetSlotCounter(player,row,data_ov002_022cf08c.turnCount+1+(data_ov002_022cf08c.turnPlayer==player));
 }
 return 0;
}
