/* Ov002_CanActivateRiryoku: clamp `Ov002_CountFittingSlots()` result to {0, 2}.
 *
 *     bl Ov002_CountFittingSlots
 *     cmp r0, #2
 *     movlt r0, #0
 *     movge r0, #2
 *
 * Note source order: writing `if (x < 2) return 0; return 2;` produces
 * the right `movlt; movge` order — the alternative `if (x >= 2) return 2;
 * return 0;` produced `movge; movlt` (reversed) and broke the byte match.
 */

#include "../game/ov002_effect.h"

extern int Ov002_CountFittingSlots(Ov002Effect *effect);

int Ov002_CanActivateRiryoku(Ov002Effect *arg0, Ov002Effect *unused1) {
    int x = Ov002_CountFittingSlots(arg0);
    if (x < 2) return 0;
    return 2;
}
