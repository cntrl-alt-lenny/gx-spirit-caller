/* func_ov002_021efb74: is this a card in a monster slot of the other player whose value is set and
 * which func_ov002_021c1d64 does not rule out? */
#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
} Card;

extern int func_ov002_021c1d64(Card *self, int player, int slot);

int func_ov002_021efb74(Card *self, int player, int slot) {
    if (player == self->player) return 0;
    if (slot >= 5) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[slot].value == 0) return 0;
    return func_ov002_021c1d64(self, player, slot) == 0;
}
