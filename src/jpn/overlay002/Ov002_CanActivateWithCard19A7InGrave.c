#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"

/* Ov002_CanActivateWithCard19A7InGrave: helper(bit0, 0x19a7) != 0.
 *
 *   ldrh r0; ldr r1, [pc, #N] (= 0x19a7); lsl/lsr → bit0
 *   bl helper(bit0, 0x19a7); cmp #0; movne #1; moveq #0; pop
 */

int Ov002_CanActivateWithCard19A7InGrave(Ov002Effect *self) {
    return Ov002_CountInGraveByExactId(self->player, 0x19a7) != 0;
}
