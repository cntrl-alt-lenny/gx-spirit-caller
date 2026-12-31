#include "../game/ov002_turn_view.h"
#include "ov002_core.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveRecklessGreed(Ov002Effect *self) {
    if (self->effectNegated != 0) {
        return 0;
    }
    if (Ov002_QueueEffectDraw(self->player, 2) != 0) {
        int match = (data_ov002_022d008c.turnPlayer == self->player) ? 1 : 0;
        unsigned char tmp = (unsigned char)(match + 3);
        u16 packed = (tmp << 4) | 1;
        Ov002_QueueAddPlayerEffect(self->player, self->id, packed, 0);
    }
    return 0;
}
