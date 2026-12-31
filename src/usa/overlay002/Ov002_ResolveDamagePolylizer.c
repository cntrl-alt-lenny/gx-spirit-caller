#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveDamagePolylizer(Ov002Effect *self, Ov002Effect *other) {
    int n;
    Ov002CardWord *w;
    other->activationNegated = 1;
    other->effectNegated = other->activationNegated;
    other->sendToGrave = other->effectNegated;
    w = &gOv002_Duel.players[other->player & 1].slots[other->slot].card;
    if (w->player + (w->index << 1) == other->copy) {
        Ov002_DisableSlotCopyAndShowNegation(other->player, other->slot, other->copy);
    }
    Ov002_BeginEventGroup();
    for (n = 0; n < 2; n++) {
        Ov002_QueueEffectDraw(gOv002_Duel.turnPlayer ^ n, 1);
    }
    Ov002_EndEventGroup();
    return 0;
}
