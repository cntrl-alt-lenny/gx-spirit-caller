#include "game/ov002_areas.h"

/* Ov002_CanActivateRitualForegone: C-39b helper1(bit0, 11, f0) ne-check + tail-call.
 *
 * Same helper1 signature as Ov002_CanActivateInstantFusion and 02206954, different polarity:
 * here `!= 0 → return 0`.
 */

struct F0220dc5c_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F0220dc5c_Self { unsigned short f0; struct F0220dc5c_F2 f2; };

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
struct Ov002Effect;
extern int Ov002_CanActivateSummonFromHandList(struct F0220dc5c_Self *effect, struct Ov002Effect *context);

int Ov002_CanActivateRitualForegone(struct F0220dc5c_Self *self, struct Ov002Effect *arg1) {
    if (Ov002_SlotHasEffect(self->f2.bit0, PLAYER_EFFECTS, self->f0) != 0) return 0;
    return Ov002_CanActivateSummonFromHandList(self, arg1);
}
