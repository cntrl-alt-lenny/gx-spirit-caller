#include "game/ov002_areas.h"

/* Ov002_CanActivateDiceReRoll: helper(bit0, 11, f0, 2) == 0.
 *
 *     push {r3, lr}; ldrh r3; ldrh r2 (f0); mov r1, #11
 *     lsl/lsr → bit0; mov r3, #2; bl helper(bit0, 11, f0, 2)
 *     cmp #0; moveq #1; movne #0; pop
 *
 * Brief 228 leftover — V8-extended (4-arg with 2 literals).
 */

struct F02206fb4_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02206fb4_Self {
    unsigned short f0;
    struct F02206fb4_F2 f2;
};
extern int Ov002_SlotHasEffectKind(unsigned int player, unsigned int slot, unsigned int effectId,
        unsigned int kind);

int Ov002_CanActivateDiceReRoll(struct F02206fb4_Self *self) {
    return Ov002_SlotHasEffectKind(self->f2.bit0, PLAYER_EFFECTS, self->f0, 2) == 0;
}
