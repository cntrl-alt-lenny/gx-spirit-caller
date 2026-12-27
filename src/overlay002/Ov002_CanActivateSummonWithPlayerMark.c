#include "game/ov002_areas.h"

/* Ov002_CanActivateSummonWithPlayerMark: C-39b helper1(bit0, 11, f0) eq-check + tail-call. */

struct F02206954_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F02206954_Self { unsigned short f0; struct F02206954_F2 f2; };

extern int Ov002_SlotHasEffect(unsigned int player, int slot, unsigned short effectId);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct F02206954_Self *effect, int arg1);

int Ov002_CanActivateSummonWithPlayerMark(struct F02206954_Self *self, int arg1) {
    if (Ov002_SlotHasEffect(self->f2.bit0, PLAYER_EFFECTS, self->f0) == 0) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
