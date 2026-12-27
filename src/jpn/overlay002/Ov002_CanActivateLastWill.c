#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Self { unsigned short id; unsigned short b0 : 1; unsigned short rest : 15; };

extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Self *effect, int unused1);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

int Ov002_CanActivateLastWill(struct Self *self, int arg) {
    if (arg != 0)
        return 0;
    if (data_ov002_022cf08c.turnPlayer != self->b0)
        return 0;
    if (data_ov002_022cf08c.flags & 1)
        return 0;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0)
        return 0;
    if (!(((data_ov002_022cf08c.players[self->b0 & 1].slots[PLAYER_EFFECTS].flags >> 25) & 0x7f) &
            1))
        return 0;
    if (Ov002_SlotHasEffect(self->b0, PLAYER_EFFECTS, self->id) != 0)
        return 1;
    return 0;
}
