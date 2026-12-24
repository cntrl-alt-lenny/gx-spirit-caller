/* Ov002_FitsSlotYZTankDragon: is this an inactive card in a monster slot of the other player that the
 * effect may act on? */
#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
} Card;

extern int func_ov002_021c1e10(Card *self, int player, int slot);

int Ov002_FitsSlotYZTankDragon(Card *self, int player, int slot) {
    if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id == 0) return 0;
    if (player == self->player) return 0;
    if (slot > 4) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[slot].active != 0) return 0;
    return func_ov002_021c1e10(self, player, slot) != 0;
}
