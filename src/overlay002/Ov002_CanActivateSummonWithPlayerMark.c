#include "game/ov002_areas.h"

/* Ov002_CanActivateSummonWithPlayerMark: C-39b helper1(bit0, 11, f0) eq-check + tail-call. */

struct F02206954_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F02206954_Self { unsigned short f0; struct F02206954_F2 f2; };

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);

int Ov002_CanActivateSummonWithPlayerMark(struct F02206954_Self *self, struct Ov002Effect *arg1) {
    if (Ov002_SlotHasEffect(self->f2.bit0, PLAYER_EFFECTS, self->f0) == 0) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg1);
}
