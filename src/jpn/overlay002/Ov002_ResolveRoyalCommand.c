#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern int Card_GetFlipKind(int id);

int Ov002_ResolveRoyalCommand(Ov002Effect *p, u16 *q)
{
    int key = p->copy;
    Ov002CardWord *row = &gOv002_Duel.players[p->player & 1].slots[p->slot].card;
    if (key != row->index * 2 + row->player) {
        return 0;
    }
    if (q != 0) {
        if (Card_GetFlipKind(*q) == 1) {
            p->activationNegated = 1;
            p->effectNegated = p->activationNegated;
        }
    }
    return 0;
}
