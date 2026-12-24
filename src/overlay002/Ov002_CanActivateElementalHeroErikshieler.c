/* Ov002_CanActivateElementalHeroErikshieler: returns 1 iff the two players' `removedCount` in
 * `data_ov002_022cf16c` add up to non-zero.
 *
 *     ldr r0, .L_0220c8cc
 *     ldr r1, [r0, #0x1c]
 *     ldr r0, [r0, #0x884]
 *     adds r0, r1, r0          ; flags-setting add
 *     movne r0, #0x1
 *     moveq r0, #0x0
 *     bx  lr
 *
 * mwcc folds the "add then test for non-zero" into `adds` (flag-setting
 * variant) and a predicated mov pair.
 */
#include "game/ov002_duel.h"

int Ov002_CanActivateElementalHeroErikshieler(void) {
    return (data_ov002_022cf16c.players[0].removedCount + data_ov002_022cf16c.players[1].removedCount) != 0;
}
