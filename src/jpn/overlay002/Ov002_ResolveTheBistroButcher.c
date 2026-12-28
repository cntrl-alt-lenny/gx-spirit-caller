#include "../game/ov002_effect.h"

/* Ov002_ResolveTheBistroButcher: helper(1-bit0, 2); return 0.
 *
 *   ldrh r0; mov r1, #2; lsl/lsr → bit0; rsb r0, r0, #1 → !bit0
 *   bl helper(!bit0, 2); mov r0, #0; pop
 */

extern int Ov002_DrawCards(int player, int count);

int Ov002_ResolveTheBistroButcher(Ov002Effect *self) {
    Ov002_DrawCards(1 - self->player, 2);
    return 0;
}
