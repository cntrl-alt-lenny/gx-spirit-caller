/* func_ov002_022968bc: compare the card.id in slot 10 of the player
 * (self->b0) against the constant 0x175e. */
#include "game/ov002_duel.h"
#include "ov002_core.h"

int func_ov002_022968bc(struct Ov002Self *self) {
    int player = self->b0 & 1;
    Ov002Player *row = &data_ov002_022cf16c.players[player];
    return 0x175e == row->slots[10].card.id;
}
