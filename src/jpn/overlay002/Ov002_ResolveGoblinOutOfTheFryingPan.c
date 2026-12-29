#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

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
