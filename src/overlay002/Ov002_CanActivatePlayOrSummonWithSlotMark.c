#include "game/ov002_areas.h"

/* Ov002_CanActivatePlayOrSummonWithSlotMark (ov002): branch split on w2's bits[12:13] (f12):
 * if 0, guard a bit17 test on data_ov002_022cf288[b0*0x868] then call
 * Ov002_SlotHasEffect(b0,0xb,0x12f3); else guard Ov002_SlotHasEffect and
 * data_ov002_022cf17c[b0*0x868]!=0 before tail-calling Ov002_CanActivateSpecialSummonWithFreeZone.
 * C-60 table family.
 */

typedef unsigned short u16;
typedef unsigned int u32;

struct Self0220bafc {
    u16 f0;
    struct { u16 b0 : 1; u16 f1 : 5; u16 kind : 6; u16 f12 : 2; u16 _t : 2; } w2; /* +0x2 */
    unsigned char _pad4[0x10];
    u32 w;                                                                        /* +0x14 */
};

extern unsigned char data_ov002_022cf288[];
extern unsigned char data_ov002_022cf17c[];
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Self0220bafc *effect, int arg1);

int Ov002_CanActivatePlayOrSummonWithSlotMark(struct Self0220bafc *self, int arg1) {
    if (self->w2.f12 != 0) {
        goto split;
    }
    {
        u32 word = *(u32 *)(data_ov002_022cf288 + (self->w2.b0 & 1) * 0x868);
        if (((word >> 17) & 1) != 0) {
            return 0;
        }
        return Ov002_SlotHasEffect(self->w2.b0, PLAYER_EFFECTS, 0x12f3) == 0 ? 1 : 0;
    }
split:
    if (Ov002_SlotHasEffect(self->w2.b0, self->w2.f1, self->f0) == 0) {
        return 0;
    }
    if (*(u32 *)(data_ov002_022cf17c + (self->w2.b0 & 1) * 0x868) == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
