/* Ov002_CanActivateStraightFlush: self's +2 halfword carries an asymmetric 6-bit
 * dispatch field (bits 6-11) and a bit0 flag (same shape as
 * Ov002_CanActivateSebeksBlessing); bail if the 6-bit field is 0x23, else scan
 * slots 5-9 of the other player: 0 if a card.id is 0, else 1. No calls inside the loop. */
#include "../game/ov002_duel.h"

union F2 {
    unsigned short raw;
    struct { unsigned short b0 : 1; } bits;
};
struct Self { unsigned short f0; union F2 f2; };

int Ov002_CanActivateStraightFlush(struct Self *self) {
    int field6 = ((unsigned)(self->f2.raw << 20)) >> 26;
    int i;
    Ov002Slot *slot;
    if (field6 == 0x23)
        goto fail;
    slot = &data_ov002_022cf08c.players[(1 - self->f2.bits.b0) & 1].slots[5];
    for (i = 5; i < 10; i++) {
        if (slot->card.id == 0)
            return 0;
        slot++;
    }
    return 1;
fail:
    return 0;
}
