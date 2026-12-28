#include "../game/ov002_chain.h"

extern void Ov002_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveGoblinOutOfTheFryingPan(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002CardWord *row;

    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;

    row = &gOv002_Duel.players[previous->player & 1].slots[previous->slot].card;
    if (row->index * 2 + row->player == previous->copy) {
        Ov002_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
        Ov002_ReturnSlotToHand(effect, previous->player, previous->slot);
    }
    return 0;
}
