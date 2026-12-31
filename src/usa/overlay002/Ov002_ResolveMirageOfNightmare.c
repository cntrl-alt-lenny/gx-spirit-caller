#include "../game/ov002_duel.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_effects.h"

#include "../game/ov002_effect.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
                                     int kindAndParameter, unsigned short value);
int Ov002_ResolveMirageOfNightmare(Ov002Effect *self) {
    if (self->effectNegated) {
        return 0;
    }
    if (self->copy != (gOv002_Duel.players[self->player & 1].slots[self->slot].card.index * 2 +
                       gOv002_Duel.players[self->player & 1].slots[self->slot].card.player)) {
        return 0;
    }
    if (gOv002_Duel.turnPlayer != self->player) {
        int n = 4 - gOv002_Duel.players[self->player & 1].handCount;
        if (n != 0 && Ov002_QueueEffectDraw(self->player, n) != 0) {
            Ov002_QueueAddSlotEffect(self->player, self->slot, self->id, 0x11, (u16)n);
        }
    } else {
        int n = Ov002_GetSlotEffectValue(self->player, self->slot, self->id);
        if (n > 0) {
            Ov002_RequestRandomDiscard(self->player, 0, n);
        }
    }
    return 0;
}
