#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* This event packs the summoned card into Ov002Effect.value. */
struct Self0 {
    char _pad[0x14];
    unsigned int f14lo9 : 9;
    unsigned int bit9 : 1;
    unsigned int f14mid4 : 4;
    unsigned int : 18;
};

int Ov002_ResolveForcedBack(struct Self0 *self) {
    Ov002_DisableSlotCopyAndShowNegation(self->bit9, self->f14mid4, self->f14lo9);
    {
        u32 mask = 1u << (self->bit9 * 16 + self->f14mid4);
        Ov002_MoveSlotsByEffect((Ov002Effect *)self, mask, HAND, 8);
    }
    return 0;
}
