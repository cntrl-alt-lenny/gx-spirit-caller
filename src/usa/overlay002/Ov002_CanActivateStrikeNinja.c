#include "game/ov002_areas.h"
#include "ov002_core.h"

struct Ov002Field4 {
    unsigned short _pad_lo : 6;
    unsigned short f6_9 : 9;
    unsigned short _pad_hi : 1;
};

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateStrikeNinja(struct Ov002Self *self) {
    struct Ov002Field4 *f4 = (struct Ov002Field4 *)((char *)self + 4);

    if (Ov002_SlotHasEffectValue(self->b0, PLAYER_EFFECTS, 0x16b8, f4->f6_9) != 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(self->b0, self->b0) == 0) {
        return 0;
    }
    return Ov002_CountListableCards(self->b0, self->f0, 0) >= 2;
}
