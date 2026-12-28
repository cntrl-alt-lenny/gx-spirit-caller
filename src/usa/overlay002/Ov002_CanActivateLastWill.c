#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Self { unsigned short id; unsigned short b0 : 1; unsigned short rest : 15; };

struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

int Ov002_CanActivateLastWill(struct Self *self, struct Ov002Effect *arg) {
    if (arg != 0)
        return 0;
    if (gOv002_Duel.turnPlayer != self->b0)
        return 0;
    if (gOv002_Duel.flags & 1)
        return 0;
    if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg) == 0)
        return 0;
    if (!(((gOv002_Duel.players[self->b0 & 1].slots[PLAYER_EFFECTS].flags >> 25) & 0x7f) &
            1))
        return 0;
    if (Ov002_SlotHasEffect(self->b0, PLAYER_EFFECTS, self->id) != 0)
        return 1;
    return 0;
}
