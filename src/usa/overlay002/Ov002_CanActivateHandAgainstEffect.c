#include "../game/ov002_chain.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_selection.h"

int Ov002_CanActivateHandAgainstEffect(int player, int index, Ov002Effect *other) {
    Ov002Effect card;
    int *z = (int *)&card;
    Ov002CardWord *p = &gOv002_Duel.players[player & 1].hand[index];
    z[0] = 0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    z[4] = 0;
    z[5] = 0;
    card.player = (u16)player;
    card.slot = HAND;
    card.id = p->id;
    card.swapPlayer = 0;
    card.copy = (u16)(p->player + (p->index << 1));
    return Ov002_CanPlayHandOrSetCard(&card, other);
}
