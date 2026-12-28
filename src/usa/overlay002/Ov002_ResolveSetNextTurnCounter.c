#include "../game/ov002_duel.h"

struct Input { u16 card; u16 player:1; u16 row:5; u16 rest:10; u16 pad:6; u16 number:9; u16 rest4:1; };

extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
int Ov002_ResolveSetNextTurnCounter(struct Input *self) {
 int player=self->player;
 int row=self->row;
 Ov002Slot *slot = &gOv002_Duel.players[player&1].slots[row];
 if (self->number != slot->card.index*2+slot->card.player) return 0;
 if (gOv002_Duel.players[player&1].slots[row].active!=0) {
  Ov002_QueueSetSlotCounter(player,row,gOv002_Duel.turnCount+1+(gOv002_Duel.turnPlayer==player));
 }
 return 0;
}
