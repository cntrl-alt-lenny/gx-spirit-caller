#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveFusionGuard(Ov002Effect *self, Ov002Effect *other) {
    int n;
    Ov002CardWord *w;
    if (gOv002_Duel.players[self->player & 1].extraCount == 0) {
        return 0;
    }
    other->activationNegated = 1;
    other->effectNegated = other->activationNegated;
    other->sendToGrave = other->effectNegated;
    w = &gOv002_Duel.players[other->player & 1].slots[other->slot].card;
    if (w->player + (w->index << 1) == other->copy) {
        Ov002_DisableSlotCopyAndShowNegation(other->player, other->slot, other->copy);
    }
    n = Ov002_Random(gOv002_Duel.players[self->player & 1].extraCount);
    w = &gOv002_Duel.players[self->player & 1].extra[n];
    Ov002_SendDeckCardsToGraveOrRemoveByName(self->player, w->id, 0, 0);
    return 0;
}
