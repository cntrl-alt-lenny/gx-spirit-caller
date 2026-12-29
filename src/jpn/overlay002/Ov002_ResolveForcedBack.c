#include "../game/ov002_effect.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* This event packs the summoned card into Ov002Effect.value. */

int Ov002_ResolveForcedBack(Ov002Effect *self) {
    Ov002_DisableSlotCopyAndShowNegation(self->eventPlayer, self->eventSlot, self->eventCopy);
    {
        u32 mask = 1u << (self->eventPlayer * 16 + self->eventSlot);
        Ov002_MoveSlotsByEffect((Ov002Effect *)self, mask, HAND, 8);
    }
    return 0;
}
