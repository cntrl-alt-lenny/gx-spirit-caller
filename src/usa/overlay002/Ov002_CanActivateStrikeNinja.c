#include "ov002_core.h"

struct Ov002Field4 {
    unsigned short _pad_lo : 6;
    unsigned short f6_9 : 9;
    unsigned short _pad_hi : 1;
};

extern int Ov002_SlotHasEffectValue(int b0, int k, int konst, int field9);
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CountListableCards(int b0, int f0, int zero);

int Ov002_CanActivateStrikeNinja(struct Ov002Self *self) {
    struct Ov002Field4 *f4 = (struct Ov002Field4 *)((char *)self + 4);

    if (Ov002_SlotHasEffectValue(self->b0, 11, 0x16b8, f4->f6_9) != 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(self->b0, self->b0) == 0) {
        return 0;
    }
    return Ov002_CountListableCards(self->b0, self->f0, 0) >= 2;
}
