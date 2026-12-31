#include "../game/ov002_effect.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CanAttachUnionToSlot(Ov002Effect *self, int a, int b) {
    int r = Ov002_FindAttachedUnion(a, b, 0);
    if (r == 0xffff ||
        r == (unsigned short)((unsigned char)self->player | ((unsigned char)self->slot << 8))) {
        return 1;
    }
    return 0;
}
