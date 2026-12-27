#include "ov002_core.h"

struct SelfB4 {
    u16 f0;
    u16 b0 : 1;
    u16 pad0 : 11;
    u16 twobit : 2;
    u16 pad1 : 2;
    u16 pad2 : 6;
    u16 field9 : 9;
    u16 pad3 : 1;
};

extern int Ov002_GoesToGrave(int field9);
extern int Card_IsMonster(int id);
extern int Ov002_GetDiscardSides(struct SelfB4 *other);

int Ov002_CanActivateReplyToForcedDiscard(struct SelfB4 *self, struct SelfB4 *other) {
    if (Ov002_GoesToGrave(self->field9) == 0) return 0;
    if (other == 0) return 0;
    if (other->b0 == self->b0) return 0;
    if (Card_IsMonster(other->f0) == 0) {
        if (other->twobit != 0) return 0;
    }
    return (Ov002_GetDiscardSides(other) & 2) > 0;
}
